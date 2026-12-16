// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project instalment inputs as supplied by the quoting front ends.
struct EmeaProjectInstalmentInput {
    std::string instalment_no{};
    std::string project_ref{};
    int line_count{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    int container_count{};
    std::string created_by{};
    std::string peril_code{};
    std::string country_code{};
    int quantity{};
    std::string cargo_class{};
};

/// EmeaProjectInstalmentRater approves emea project instalment ahead of the audit cut-off.
class EmeaProjectInstalmentRater {
public:
    explicit EmeaProjectInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectInstalmentInput& in) const;
    double rateCommission(const EmeaProjectInstalmentInput& in) const;
    double rateDiscount(const EmeaProjectInstalmentInput& in) const;
    double rateExcessByAge(const EmeaProjectInstalmentInput& in) const;
    double rateSurcharge(const EmeaProjectInstalmentInput& in) const;
    double rateExcess(const EmeaProjectInstalmentInput& in) const;
    double rateBrokerageByClass(const EmeaProjectInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaProjectInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
