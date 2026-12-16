// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet coverage inputs as supplied by the quoting front ends.
struct IberiaFleetCoverageInput {
    std::string coverage_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string port_of_loading{};
    double rate_pct{};
    double sum_insured{};
    std::string insured_name{};
    int container_count{};
    std::string treaty_ref{};
    std::string settlement_date{};
    int priority{};
    bool lien_flag{};
    double gross_amount{};
};

/// IberiaFleetCoverageRater reconciles iberia fleet coverage before it reaches the ledger.
class IberiaFleetCoverageRater {
public:
    explicit IberiaFleetCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetCoverageInput& in) const;
    double rateDiscountByClass(const IberiaFleetCoverageInput& in) const;
    double rateExcessByRoute(const IberiaFleetCoverageInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetCoverageInput& in) const;
    double rateReserveForPeril(const IberiaFleetCoverageInput& in) const;
    double rateSurchargeByClass(const IberiaFleetCoverageInput& in) const;
    double rateLoading(const IberiaFleetCoverageInput& in) const;
    double rateBrokerageByRoute(const IberiaFleetCoverageInput& in) const;
    double rateExcessForTerm(const IberiaFleetCoverageInput& in) const;
    double rateCommissionByAge(const IberiaFleetCoverageInput& in) const;
    double rateSurcharge(const IberiaFleetCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaFleetCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
