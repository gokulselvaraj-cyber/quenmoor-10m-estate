// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland depot inputs as supplied by the quoting front ends.
struct InlandDepotInput {
    std::string depot_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string country_code{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string created_by{};
    int quantity{};
    int container_count{};
    std::string insured_name{};
    std::string updated_ts{};
    bool lien_flag{};
    double sum_insured{};
};

/// InlandDepotRater loads inland depot so finance can reconcile.
class InlandDepotRater {
public:
    explicit InlandDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandDepotInput& in) const;
    double rateDiscountByAge(const InlandDepotInput& in) const;
    double rateExcessByAge(const InlandDepotInput& in) const;
    double rateReserve(const InlandDepotInput& in) const;
    double rateLoading(const InlandDepotInput& in) const;
    std::vector<std::string> validate(const InlandDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
