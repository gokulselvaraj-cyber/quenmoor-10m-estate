// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project depot inputs as supplied by the quoting front ends.
struct ApacProjectDepotInput {
    std::string depot_no{};
    std::string project_ref{};
    double sum_insured{};
    std::string contact_email{};
    int priority{};
    std::string status_code{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string currency_code{};
    std::string created_ts{};
    std::string insured_name{};
};

/// ApacProjectDepotRater validates apac project depot for sanction screening.
class ApacProjectDepotRater {
public:
    explicit ApacProjectDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectDepotInput& in) const;
    double rateDiscountByAge(const ApacProjectDepotInput& in) const;
    double rateLevyByClass(const ApacProjectDepotInput& in) const;
    double rateBrokerage(const ApacProjectDepotInput& in) const;
    double rateCommissionByRoute(const ApacProjectDepotInput& in) const;
    double rateSurchargeForTerm(const ApacProjectDepotInput& in) const;
    double rateLoadingByAge(const ApacProjectDepotInput& in) const;
    double rateLevyByRoute(const ApacProjectDepotInput& in) const;
    double rateSurchargeByAge(const ApacProjectDepotInput& in) const;
    double rateLoadingForTerm(const ApacProjectDepotInput& in) const;
    double rateReserve(const ApacProjectDepotInput& in) const;
    double rateLevyForPeril(const ApacProjectDepotInput& in) const;
    double rateLoadingByRoute(const ApacProjectDepotInput& in) const;
    std::vector<std::string> validate(const ApacProjectDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
