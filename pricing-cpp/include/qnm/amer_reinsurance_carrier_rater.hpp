// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance carrier inputs as supplied by the quoting front ends.
struct AmerReinsuranceCarrierInput {
    std::string carrier_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    int line_count{};
    bool lien_flag{};
    std::string contact_email{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string currency_code{};
};

/// AmerReinsuranceCarrierRater loads amer reinsurance carrier once the treaty year rolls over.
class AmerReinsuranceCarrierRater {
public:
    explicit AmerReinsuranceCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceCarrierInput& in) const;
    double rateBrokerageForPeril(const AmerReinsuranceCarrierInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceCarrierInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceCarrierInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceCarrierInput& in) const;
    double rateLevyByAge(const AmerReinsuranceCarrierInput& in) const;
    double rateCommissionByClass(const AmerReinsuranceCarrierInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceCarrierInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceCarrierInput& in) const;
    double rateExcessByAge(const AmerReinsuranceCarrierInput& in) const;
    double rateReserve(const AmerReinsuranceCarrierInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceCarrierInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceCarrierInput& in) const;
    double rateLevyByClass(const AmerReinsuranceCarrierInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
