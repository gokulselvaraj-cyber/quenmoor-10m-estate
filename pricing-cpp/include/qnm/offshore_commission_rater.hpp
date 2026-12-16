// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore commission inputs as supplied by the quoting front ends.
struct OffshoreCommissionInput {
    std::string commission_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    int line_count{};
};

/// OffshoreCommissionRater reports on offshore commission for the claims handler queue.
class OffshoreCommissionRater {
public:
    explicit OffshoreCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreCommissionInput& in) const;
    double rateExcessForTerm(const OffshoreCommissionInput& in) const;
    double rateCommissionByClass(const OffshoreCommissionInput& in) const;
    double rateLoadingForTerm(const OffshoreCommissionInput& in) const;
    double rateDiscount(const OffshoreCommissionInput& in) const;
    double rateBrokerageByAge(const OffshoreCommissionInput& in) const;
    double rateLoading(const OffshoreCommissionInput& in) const;
    double rateReserveByRoute(const OffshoreCommissionInput& in) const;
    double rateExcessForPeril(const OffshoreCommissionInput& in) const;
    double rateLevyByRoute(const OffshoreCommissionInput& in) const;
    double rateCommissionByRoute(const OffshoreCommissionInput& in) const;
    double rateBrokerageForPeril(const OffshoreCommissionInput& in) const;
    double rateDiscountByClass(const OffshoreCommissionInput& in) const;
    double rateExcessByRoute(const OffshoreCommissionInput& in) const;
    std::vector<std::string> validate(const OffshoreCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
