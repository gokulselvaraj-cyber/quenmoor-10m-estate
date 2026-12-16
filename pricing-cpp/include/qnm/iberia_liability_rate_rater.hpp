// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability rate inputs as supplied by the quoting front ends.
struct IberiaLiabilityRateInput {
    std::string rate_no{};
    std::string liability_ref{};
    std::string remarks{};
    double net_amount{};
    std::string peril_code{};
    bool lien_flag{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string insured_name{};
    std::string vessel_name{};
};

/// IberiaLiabilityRateRater archives iberia liability rate for the nightly close.
class IberiaLiabilityRateRater {
public:
    explicit IberiaLiabilityRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityRateInput& in) const;
    double rateSurchargeForTerm(const IberiaLiabilityRateInput& in) const;
    double rateCommissionByAge(const IberiaLiabilityRateInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityRateInput& in) const;
    double rateReserveByClass(const IberiaLiabilityRateInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
