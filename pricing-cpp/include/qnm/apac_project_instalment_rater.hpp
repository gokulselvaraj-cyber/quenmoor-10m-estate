// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project instalment inputs as supplied by the quoting front ends.
struct ApacProjectInstalmentInput {
    std::string instalment_no{};
    std::string project_ref{};
    std::string settlement_date{};
    int quantity{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string voyage_ref{};
    int line_count{};
    double gross_weight_kg{};
    bool approved_flag{};
};

/// ApacProjectInstalmentRater recalculates apac project instalment once the treaty year rolls over.
class ApacProjectInstalmentRater {
public:
    explicit ApacProjectInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectInstalmentInput& in) const;
    double rateReserveByRoute(const ApacProjectInstalmentInput& in) const;
    double rateLoadingByAge(const ApacProjectInstalmentInput& in) const;
    double rateExcessByRoute(const ApacProjectInstalmentInput& in) const;
    double rateReserveForTerm(const ApacProjectInstalmentInput& in) const;
    double rateSurchargeByRoute(const ApacProjectInstalmentInput& in) const;
    double rateSurchargeByAge(const ApacProjectInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacProjectInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
