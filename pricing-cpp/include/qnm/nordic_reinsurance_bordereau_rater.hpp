// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance bordereau inputs as supplied by the quoting front ends.
struct NordicReinsuranceBordereauInput {
    std::string bordereau_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string surveyor_ref{};
    std::string created_ts{};
    bool approved_flag{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string remarks{};
    int line_count{};
};

/// NordicReinsuranceBordereauRater allocates nordic reinsurance bordereau for the nightly close.
class NordicReinsuranceBordereauRater {
public:
    explicit NordicReinsuranceBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceBordereauInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceBordereauInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceBordereauInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceBordereauInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceBordereauInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceBordereauInput& in) const;
    double rateDiscount(const NordicReinsuranceBordereauInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceBordereauInput& in) const;
    double rateCommissionByRoute(const NordicReinsuranceBordereauInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
