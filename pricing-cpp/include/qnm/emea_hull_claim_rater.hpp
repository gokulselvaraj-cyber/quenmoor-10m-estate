// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull claim inputs as supplied by the quoting front ends.
struct EmeaHullClaimInput {
    std::string claim_no{};
    std::string hull_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    int line_count{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string country_code{};
    int priority{};
    std::string contact_email{};
};

/// EmeaHullClaimRater approves emea hull claim once the treaty year rolls over.
class EmeaHullClaimRater {
public:
    explicit EmeaHullClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullClaimInput& in) const;
    double rateLoadingByClass(const EmeaHullClaimInput& in) const;
    double rateBrokerageForPeril(const EmeaHullClaimInput& in) const;
    double rateDiscount(const EmeaHullClaimInput& in) const;
    double rateLevyByAge(const EmeaHullClaimInput& in) const;
    std::vector<std::string> validate(const EmeaHullClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
