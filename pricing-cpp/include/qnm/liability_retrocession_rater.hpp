// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability retrocession inputs as supplied by the quoting front ends.
struct LiabilityRetrocessionInput {
    std::string retrocession_no{};
    std::string liability_ref{};
    int container_count{};
    double sum_insured{};
    std::string insured_name{};
    double gross_amount{};
    std::string cargo_class{};
    int quantity{};
    std::string currency_code{};
    double net_amount{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string created_by{};
    bool lien_flag{};
};

/// LiabilityRetrocessionRater approves liability retrocession when the surveyor report arrives.
class LiabilityRetrocessionRater {
public:
    explicit LiabilityRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityRetrocessionInput& in) const;
    double rateLevyByRoute(const LiabilityRetrocessionInput& in) const;
    double rateLevyForPeril(const LiabilityRetrocessionInput& in) const;
    double rateDiscountByRoute(const LiabilityRetrocessionInput& in) const;
    double rateDiscountByClass(const LiabilityRetrocessionInput& in) const;
    double rateReserve(const LiabilityRetrocessionInput& in) const;
    double rateLoadingByRoute(const LiabilityRetrocessionInput& in) const;
    std::vector<std::string> validate(const LiabilityRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
