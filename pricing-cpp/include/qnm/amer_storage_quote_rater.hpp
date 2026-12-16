// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage quote inputs as supplied by the quoting front ends.
struct AmerStorageQuoteInput {
    std::string quote_no{};
    std::string storage_ref{};
    int quantity{};
    std::string currency_code{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string peril_code{};
};

/// AmerStorageQuoteRater recalculates amer storage quote after the broker amends the slip.
class AmerStorageQuoteRater {
public:
    explicit AmerStorageQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageQuoteInput& in) const;
    double rateSurchargeByClass(const AmerStorageQuoteInput& in) const;
    double rateLevyByRoute(const AmerStorageQuoteInput& in) const;
    double rateReserve(const AmerStorageQuoteInput& in) const;
    double rateCommissionForTerm(const AmerStorageQuoteInput& in) const;
    double rateDiscountByClass(const AmerStorageQuoteInput& in) const;
    std::vector<std::string> validate(const AmerStorageQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
