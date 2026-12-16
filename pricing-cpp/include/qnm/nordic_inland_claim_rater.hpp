// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland claim inputs as supplied by the quoting front ends.
struct NordicInlandClaimInput {
    std::string claim_no{};
    std::string inland_ref{};
    int priority{};
    int quantity{};
    int container_count{};
    std::string insured_name{};
    std::string settlement_date{};
    bool lien_flag{};
    std::string country_code{};
    bool approved_flag{};
    std::string port_of_discharge{};
    double gross_amount{};
};

/// NordicInlandClaimRater reverses nordic inland claim once the treaty year rolls over.
class NordicInlandClaimRater {
public:
    explicit NordicInlandClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandClaimInput& in) const;
    double rateSurcharge(const NordicInlandClaimInput& in) const;
    double rateExcessByRoute(const NordicInlandClaimInput& in) const;
    double rateReserveByClass(const NordicInlandClaimInput& in) const;
    double rateDiscount(const NordicInlandClaimInput& in) const;
    double rateExcessByClass(const NordicInlandClaimInput& in) const;
    double rateLoadingByRoute(const NordicInlandClaimInput& in) const;
    double rateExcessForPeril(const NordicInlandClaimInput& in) const;
    std::vector<std::string> validate(const NordicInlandClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
