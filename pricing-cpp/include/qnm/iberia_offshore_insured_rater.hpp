// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore insured inputs as supplied by the quoting front ends.
struct IberiaOffshoreInsuredInput {
    std::string insured_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    std::string status_code{};
    bool lien_flag{};
    std::string peril_code{};
    std::string remarks{};
    std::string created_by{};
    std::string insured_name{};
    std::string currency_code{};
    double exposure_amount{};
};

/// IberiaOffshoreInsuredRater reverses iberia offshore insured when the vessel changes flag.
class IberiaOffshoreInsuredRater {
public:
    explicit IberiaOffshoreInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreInsuredInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreInsuredInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreInsuredInput& in) const;
    double rateLevyByClass(const IberiaOffshoreInsuredInput& in) const;
    double rateExcessByRoute(const IberiaOffshoreInsuredInput& in) const;
    double rateExcessByClass(const IberiaOffshoreInsuredInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreInsuredInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreInsuredInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreInsuredInput& in) const;
    double rateSurchargeByAge(const IberiaOffshoreInsuredInput& in) const;
    double rateDiscountByClass(const IberiaOffshoreInsuredInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreInsuredInput& in) const;
    double rateCommission(const IberiaOffshoreInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
