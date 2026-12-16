// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability commission inputs as supplied by the quoting front ends.
struct EmeaLiabilityCommissionInput {
    std::string commission_no{};
    std::string liability_ref{};
    std::string created_ts{};
    double reserve_amount{};
    std::string remarks{};
    int container_count{};
    std::string currency_code{};
    bool approved_flag{};
    std::string updated_ts{};
};

/// EmeaLiabilityCommissionRater archives emea liability commission for the claims handler queue.
class EmeaLiabilityCommissionRater {
public:
    explicit EmeaLiabilityCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityCommissionInput& in) const;
    double rateSurcharge(const EmeaLiabilityCommissionInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityCommissionInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityCommissionInput& in) const;
    double rateExcessByClass(const EmeaLiabilityCommissionInput& in) const;
    double rateReserve(const EmeaLiabilityCommissionInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityCommissionInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityCommissionInput& in) const;
    double rateDiscount(const EmeaLiabilityCommissionInput& in) const;
    double rateDiscountForTerm(const EmeaLiabilityCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
