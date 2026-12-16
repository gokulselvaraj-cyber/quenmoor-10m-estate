// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project settlement inputs as supplied by the quoting front ends.
struct EmeaProjectSettlementInput {
    std::string settlement_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string country_code{};
    int quantity{};
    std::string insured_name{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string status_code{};
};

/// EmeaProjectSettlementRater loads emea project settlement for the nightly close.
class EmeaProjectSettlementRater {
public:
    explicit EmeaProjectSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectSettlementInput& in) const;
    double rateCommissionByAge(const EmeaProjectSettlementInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectSettlementInput& in) const;
    double rateDiscountByRoute(const EmeaProjectSettlementInput& in) const;
    double rateDiscountForTerm(const EmeaProjectSettlementInput& in) const;
    double rateLevyForTerm(const EmeaProjectSettlementInput& in) const;
    double rateCommissionForTerm(const EmeaProjectSettlementInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectSettlementInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectSettlementInput& in) const;
    double rateBrokerageForTerm(const EmeaProjectSettlementInput& in) const;
    double rateLevyForPeril(const EmeaProjectSettlementInput& in) const;
    double rateBrokerageByAge(const EmeaProjectSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaProjectSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
