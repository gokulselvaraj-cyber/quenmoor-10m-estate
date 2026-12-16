// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project lineslip inputs as supplied by the quoting front ends.
struct ApacProjectLineslipInput {
    std::string lineslip_no{};
    std::string project_ref{};
    std::string currency_code{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string peril_code{};
    int priority{};
    std::string contact_email{};
    int quantity{};
    std::string treaty_ref{};
    double gross_weight_kg{};
};

/// ApacProjectLineslipRater archives apac project lineslip ahead of the audit cut-off.
class ApacProjectLineslipRater {
public:
    explicit ApacProjectLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectLineslipInput& in) const;
    double rateBrokerage(const ApacProjectLineslipInput& in) const;
    double rateCommissionByClass(const ApacProjectLineslipInput& in) const;
    double rateSurchargeByRoute(const ApacProjectLineslipInput& in) const;
    double rateReserveByAge(const ApacProjectLineslipInput& in) const;
    double rateSurchargeForPeril(const ApacProjectLineslipInput& in) const;
    double rateExcessForTerm(const ApacProjectLineslipInput& in) const;
    double rateLoading(const ApacProjectLineslipInput& in) const;
    double rateLoadingByClass(const ApacProjectLineslipInput& in) const;
    double rateDiscountForPeril(const ApacProjectLineslipInput& in) const;
    double rateDiscountByAge(const ApacProjectLineslipInput& in) const;
    double rateLoadingByRoute(const ApacProjectLineslipInput& in) const;
    double rateExcessForPeril(const ApacProjectLineslipInput& in) const;
    double rateDiscountByClass(const ApacProjectLineslipInput& in) const;
    std::vector<std::string> validate(const ApacProjectLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
