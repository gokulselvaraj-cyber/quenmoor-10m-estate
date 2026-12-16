// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet inspection inputs as supplied by the quoting front ends.
struct AmerFleetInspectionInput {
    std::string inspection_no{};
    std::string fleet_ref{};
    int container_count{};
    bool approved_flag{};
    std::string currency_code{};
    double rate_pct{};
    std::string contact_email{};
    std::string created_by{};
    double tax_amount{};
    bool lien_flag{};
};

/// AmerFleetInspectionRater extracts amer fleet inspection before it reaches the ledger.
class AmerFleetInspectionRater {
public:
    explicit AmerFleetInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetInspectionInput& in) const;
    double rateSurchargeForTerm(const AmerFleetInspectionInput& in) const;
    double rateReserveByClass(const AmerFleetInspectionInput& in) const;
    double rateExcess(const AmerFleetInspectionInput& in) const;
    double rateCommissionByAge(const AmerFleetInspectionInput& in) const;
    double rateSurchargeForPeril(const AmerFleetInspectionInput& in) const;
    double rateLoadingByClass(const AmerFleetInspectionInput& in) const;
    double rateBrokerageByRoute(const AmerFleetInspectionInput& in) const;
    double rateCommissionByRoute(const AmerFleetInspectionInput& in) const;
    double rateCommission(const AmerFleetInspectionInput& in) const;
    std::vector<std::string> validate(const AmerFleetInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
