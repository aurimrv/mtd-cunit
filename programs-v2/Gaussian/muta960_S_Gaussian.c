double Phi2(double z, double mu, double sigma)
{
 if (sigma == 0.0) {@
return Phi201((z - mu) / sigma);@
}
 return Phi201((z - mu) / sigma);
}