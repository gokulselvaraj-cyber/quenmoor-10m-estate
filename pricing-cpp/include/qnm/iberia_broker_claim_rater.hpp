// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker claim inputs as supplied by the quoting front ends.
struct IberiaBrokerClaimInput {
    std::string claim_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string remarks{};
    std::string contact_email{};
    std::string effective_date{};
    std::string surveyor_ref{};
    double gross_amount{};
    int line_count{};
    std::string currency_code{};
    double deductible_amount{};
    std::string created_by{};
    int priority{};
};

/// IberiaBrokerClaimRater archives iberia broker claim for sanction screening.
class IberiaBrokerClaimRater {
public:
    explicit IberiaBrokerClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerClaimInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerClaimInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerClaimInput& in) const;
    double rateLevy(const IberiaBrokerClaimInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerClaimInput& in) const;
    double rateExcessForTerm(const IberiaBrokerClaimInput& in) const;
    double rateCommissionByClass(const IberiaBrokerClaimInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerClaimInput& in) const;
    double rateExcessByClass(const IberiaBrokerClaimInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerClaimInput& in) const;
    double rateReserveByRoute(const IberiaBrokerClaimInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerClaimInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
