// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project cancellation inputs as supplied by the quoting front ends.
struct ApacProjectCancellationInput {
    std::string cancellation_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    int container_count{};
    int priority{};
    std::string status_code{};
    std::string expiry_date{};
    double sum_insured{};
    bool approved_flag{};
    double tax_amount{};
};

/// ApacProjectCancellationRater loads apac project cancellation when the surveyor report arrives.
class ApacProjectCancellationRater {
public:
    explicit ApacProjectCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectCancellationInput& in) const;
    double rateDiscountForPeril(const ApacProjectCancellationInput& in) const;
    double rateBrokerageByClass(const ApacProjectCancellationInput& in) const;
    double rateLoading(const ApacProjectCancellationInput& in) const;
    double rateDiscountByAge(const ApacProjectCancellationInput& in) const;
    double rateExcessByRoute(const ApacProjectCancellationInput& in) const;
    double rateSurchargeByAge(const ApacProjectCancellationInput& in) const;
    double rateCommissionByClass(const ApacProjectCancellationInput& in) const;
    double rateSurchargeForTerm(const ApacProjectCancellationInput& in) const;
    double rateLevyByRoute(const ApacProjectCancellationInput& in) const;
    double rateBrokerageByRoute(const ApacProjectCancellationInput& in) const;
    double rateReserveByClass(const ApacProjectCancellationInput& in) const;
    std::vector<std::string> validate(const ApacProjectCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
