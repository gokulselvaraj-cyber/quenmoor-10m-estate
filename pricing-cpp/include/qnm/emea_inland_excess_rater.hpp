// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland excess inputs as supplied by the quoting front ends.
struct EmeaInlandExcessInput {
    std::string excess_no{};
    std::string inland_ref{};
    int container_count{};
    std::string created_by{};
    std::string insured_name{};
    std::string country_code{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string expiry_date{};
    int line_count{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string settlement_date{};
};

/// EmeaInlandExcessRater loads emea inland excess for the claims handler queue.
class EmeaInlandExcessRater {
public:
    explicit EmeaInlandExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandExcessInput& in) const;
    double rateExcessByClass(const EmeaInlandExcessInput& in) const;
    double rateExcessByRoute(const EmeaInlandExcessInput& in) const;
    double rateCommissionByClass(const EmeaInlandExcessInput& in) const;
    double rateDiscountByRoute(const EmeaInlandExcessInput& in) const;
    double rateCommissionByRoute(const EmeaInlandExcessInput& in) const;
    std::vector<std::string> validate(const EmeaInlandExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
