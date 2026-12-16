// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance limit inputs as supplied by the quoting front ends.
struct IberiaReinsuranceLimitInput {
    std::string limit_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    bool cancelled_flag{};
};

/// IberiaReinsuranceLimitRater extracts iberia reinsurance limit when the vessel changes flag.
class IberiaReinsuranceLimitRater {
public:
    explicit IberiaReinsuranceLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceLimitInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceLimitInput& in) const;
    double rateSurcharge(const IberiaReinsuranceLimitInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceLimitInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceLimitInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceLimitInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceLimitInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
