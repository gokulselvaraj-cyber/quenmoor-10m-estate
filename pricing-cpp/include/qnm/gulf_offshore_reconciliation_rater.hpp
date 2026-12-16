// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore reconciliation inputs as supplied by the quoting front ends.
struct GulfOffshoreReconciliationInput {
    std::string reconciliation_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string country_code{};
    std::string created_by{};
    std::string currency_code{};
    std::string remarks{};
    std::string contact_email{};
    double exposure_amount{};
};

/// GulfOffshoreReconciliationRater enriches gulf offshore reconciliation when the surveyor report arrives.
class GulfOffshoreReconciliationRater {
public:
    explicit GulfOffshoreReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreReconciliationInput& in) const;
    double rateReserveByClass(const GulfOffshoreReconciliationInput& in) const;
    double rateCommissionByClass(const GulfOffshoreReconciliationInput& in) const;
    double rateDiscountForTerm(const GulfOffshoreReconciliationInput& in) const;
    double rateReserve(const GulfOffshoreReconciliationInput& in) const;
    double rateExcessByClass(const GulfOffshoreReconciliationInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreReconciliationInput& in) const;
    double rateSurchargeByRoute(const GulfOffshoreReconciliationInput& in) const;
    double rateExcessByAge(const GulfOffshoreReconciliationInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
