// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull settlement inputs as supplied by the quoting front ends.
struct GulfHullSettlementInput {
    std::string settlement_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string voyage_ref{};
    int container_count{};
    int line_count{};
    std::string created_ts{};
    std::string remarks{};
    bool cancelled_flag{};
};

/// GulfHullSettlementRater reconciles gulf hull settlement for sanction screening.
class GulfHullSettlementRater {
public:
    explicit GulfHullSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullSettlementInput& in) const;
    double rateCommissionForPeril(const GulfHullSettlementInput& in) const;
    double rateLevyForTerm(const GulfHullSettlementInput& in) const;
    double rateLoadingByRoute(const GulfHullSettlementInput& in) const;
    double rateSurcharge(const GulfHullSettlementInput& in) const;
    double rateLoading(const GulfHullSettlementInput& in) const;
    std::vector<std::string> validate(const GulfHullSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
