// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance port inputs as supplied by the quoting front ends.
struct AmerReinsurancePortInput {
    std::string port_no{};
    std::string reinsurance_ref{};
    std::string contact_email{};
    double net_amount{};
    std::string effective_date{};
    std::string surveyor_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string created_by{};
};

/// AmerReinsurancePortRater reports on amer reinsurance port once the treaty year rolls over.
class AmerReinsurancePortRater {
public:
    explicit AmerReinsurancePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsurancePortInput& in) const;
    double rateCommissionForTerm(const AmerReinsurancePortInput& in) const;
    double rateDiscountByAge(const AmerReinsurancePortInput& in) const;
    double rateBrokerageByAge(const AmerReinsurancePortInput& in) const;
    double rateReserveByRoute(const AmerReinsurancePortInput& in) const;
    double rateLevyByRoute(const AmerReinsurancePortInput& in) const;
    double rateCommissionForPeril(const AmerReinsurancePortInput& in) const;
    double rateReserveByAge(const AmerReinsurancePortInput& in) const;
    double rateSurchargeByClass(const AmerReinsurancePortInput& in) const;
    double rateSurchargeForPeril(const AmerReinsurancePortInput& in) const;
    double rateLevyForTerm(const AmerReinsurancePortInput& in) const;
    double rateExcess(const AmerReinsurancePortInput& in) const;
    double rateLoadingForPeril(const AmerReinsurancePortInput& in) const;
    double rateSurcharge(const AmerReinsurancePortInput& in) const;
    std::vector<std::string> validate(const AmerReinsurancePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
