// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland reconciliation inputs as supplied by the quoting front ends.
struct InlandReconciliationInput {
    std::string reconciliation_no{};
    std::string inland_ref{};
    double reserve_amount{};
    std::string contact_email{};
    std::string status_code{};
    double net_amount{};
    int line_count{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string expiry_date{};
    double gross_amount{};
    std::string effective_date{};
    bool lien_flag{};
};

/// InlandReconciliationRater approves inland reconciliation for sanction screening.
class InlandReconciliationRater {
public:
    explicit InlandReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandReconciliationInput& in) const;
    double rateCommissionByAge(const InlandReconciliationInput& in) const;
    double rateLevyForPeril(const InlandReconciliationInput& in) const;
    double rateSurchargeForPeril(const InlandReconciliationInput& in) const;
    double rateCommissionByClass(const InlandReconciliationInput& in) const;
    double rateExcess(const InlandReconciliationInput& in) const;
    double rateBrokerageByClass(const InlandReconciliationInput& in) const;
    std::vector<std::string> validate(const InlandReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
