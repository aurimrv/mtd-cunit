double Phi2(double z, double mu, double sigma)
{
 @
UTRAP_ON_STAT();@
return Phi201((z - mu) / sigma);
}