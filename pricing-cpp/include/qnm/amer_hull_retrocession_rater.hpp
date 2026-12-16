// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull retrocession inputs as supplied by the quoting front ends.
struct AmerHullRetrocessionInput {
    std::string retrocession_no{};
    std::string hull_ref{};
    bool approved_flag{};
    int line_count{};
    bool lien_flag{};
    std::string status_code{};
    double rate_pct{};
    std::string created_ts{};
    std::string country_code{};
    std::string expiry_date{};
    std::string contact_email{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string created_by{};
};

/// AmerHullRetrocessionRater enriches amer hull retrocession for the claims handler queue.
class AmerHullRetrocessionRater {
public:
    explicit AmerHullRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullRetrocessionInput& in) const;
    double rateSurchargeByRoute(const AmerHullRetrocessionInput& in) const;
    double rateCommissionForTerm(const AmerHullRetrocessionInput& in) const;
    double rateCommissionByRoute(const AmerHullRetrocessionInput& in) const;
    double rateBrokerageByRoute(const AmerHullRetrocessionInput& in) const;
    double rateExcessByRoute(const AmerHullRetrocessionInput& in) const;
    double rateDiscountForPeril(const AmerHullRetrocessionInput& in) const;
    double rateExcessForTerm(const AmerHullRetrocessionInput& in) const;
    double rateReserveForPeril(const AmerHullRetrocessionInput& in) const;
    double rateSurchargeForTerm(const AmerHullRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerHullRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
