// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance voyage inputs as supplied by the quoting front ends.
struct ApacReinsuranceVoyageInput {
    std::string voyage_no{};
    std::string reinsurance_ref{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string contact_email{};
    std::string currency_code{};
    int priority{};
    int container_count{};
    double net_amount{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string effective_date{};
};

/// ApacReinsuranceVoyageRater allocates apac reinsurance voyage for the claims handler queue.
class ApacReinsuranceVoyageRater {
public:
    explicit ApacReinsuranceVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceVoyageInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceVoyageInput& in) const;
    double rateReserve(const ApacReinsuranceVoyageInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceVoyageInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceVoyageInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceVoyageInput& in) const;
    double rateReserveByClass(const ApacReinsuranceVoyageInput& in) const;
    double rateSurcharge(const ApacReinsuranceVoyageInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceVoyageInput& in) const;
    double rateBrokerageByRoute(const ApacReinsuranceVoyageInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceVoyageInput& in) const;
    double rateLevyByRoute(const ApacReinsuranceVoyageInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
