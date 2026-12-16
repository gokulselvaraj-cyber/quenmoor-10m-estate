// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull retrocession inputs as supplied by the quoting front ends.
struct IberiaHullRetrocessionInput {
    std::string retrocession_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    int quantity{};
    std::string contact_email{};
    std::string peril_code{};
    std::string cargo_class{};
    double rate_pct{};
    std::string expiry_date{};
    double deductible_amount{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string insured_name{};
    double net_amount{};
};

/// IberiaHullRetrocessionRater validates iberia hull retrocession for sanction screening.
class IberiaHullRetrocessionRater {
public:
    explicit IberiaHullRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullRetrocessionInput& in) const;
    double rateSurchargeByClass(const IberiaHullRetrocessionInput& in) const;
    double rateSurcharge(const IberiaHullRetrocessionInput& in) const;
    double rateReserveByRoute(const IberiaHullRetrocessionInput& in) const;
    double rateLevyByClass(const IberiaHullRetrocessionInput& in) const;
    double rateCommissionForPeril(const IberiaHullRetrocessionInput& in) const;
    double rateLoadingForTerm(const IberiaHullRetrocessionInput& in) const;
    double rateDiscountForPeril(const IberiaHullRetrocessionInput& in) const;
    double rateCommissionByAge(const IberiaHullRetrocessionInput& in) const;
    double rateBrokerageByRoute(const IberiaHullRetrocessionInput& in) const;
    double rateExcessByAge(const IberiaHullRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaHullRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
