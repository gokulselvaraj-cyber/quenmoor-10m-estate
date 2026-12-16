// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore cancellation inputs as supplied by the quoting front ends.
struct IberiaOffshoreCancellationInput {
    std::string cancellation_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    double sum_insured{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string status_code{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    bool approved_flag{};
};

/// IberiaOffshoreCancellationRater enriches iberia offshore cancellation before it reaches the ledger.
class IberiaOffshoreCancellationRater {
public:
    explicit IberiaOffshoreCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreCancellationInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreCancellationInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreCancellationInput& in) const;
    double rateReserveByClass(const IberiaOffshoreCancellationInput& in) const;
    double rateExcessByClass(const IberiaOffshoreCancellationInput& in) const;
    double rateSurcharge(const IberiaOffshoreCancellationInput& in) const;
    double rateCommission(const IberiaOffshoreCancellationInput& in) const;
    double rateExcess(const IberiaOffshoreCancellationInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreCancellationInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreCancellationInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreCancellationInput& in) const;
    double rateReserveForPeril(const IberiaOffshoreCancellationInput& in) const;
    double rateBrokerageForPeril(const IberiaOffshoreCancellationInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreCancellationInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
