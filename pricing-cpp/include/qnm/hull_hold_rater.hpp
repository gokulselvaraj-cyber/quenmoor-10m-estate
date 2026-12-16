// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull hold inputs as supplied by the quoting front ends.
struct HullHoldInput {
    std::string hold_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string remarks{};
    std::string surveyor_ref{};
    int priority{};
    int line_count{};
    std::string created_by{};
    std::string effective_date{};
    bool approved_flag{};
    std::string status_code{};
    std::string peril_code{};
};

/// HullHoldRater flags hull hold ahead of the audit cut-off.
class HullHoldRater {
public:
    explicit HullHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullHoldInput& in) const;
    double rateReserveForPeril(const HullHoldInput& in) const;
    double rateLoading(const HullHoldInput& in) const;
    double rateLoadingByClass(const HullHoldInput& in) const;
    double rateLoadingByRoute(const HullHoldInput& in) const;
    double rateLoadingForPeril(const HullHoldInput& in) const;
    double rateBrokerageByRoute(const HullHoldInput& in) const;
    double rateLevyForTerm(const HullHoldInput& in) const;
    double rateCommissionForPeril(const HullHoldInput& in) const;
    double rateDiscountForTerm(const HullHoldInput& in) const;
    std::vector<std::string> validate(const HullHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
