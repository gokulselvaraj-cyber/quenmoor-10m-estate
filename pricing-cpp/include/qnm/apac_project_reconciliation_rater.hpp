// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project reconciliation inputs as supplied by the quoting front ends.
struct ApacProjectReconciliationInput {
    std::string reconciliation_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string contact_email{};
    int container_count{};
};

/// ApacProjectReconciliationRater loads apac project reconciliation when the surveyor report arrives.
class ApacProjectReconciliationRater {
public:
    explicit ApacProjectReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectReconciliationInput& in) const;
    double rateDiscountByClass(const ApacProjectReconciliationInput& in) const;
    double rateDiscountByRoute(const ApacProjectReconciliationInput& in) const;
    double rateCommissionByAge(const ApacProjectReconciliationInput& in) const;
    double rateSurchargeForPeril(const ApacProjectReconciliationInput& in) const;
    double rateReserveByClass(const ApacProjectReconciliationInput& in) const;
    double rateLoadingForTerm(const ApacProjectReconciliationInput& in) const;
    double rateSurchargeByClass(const ApacProjectReconciliationInput& in) const;
    double rateReserveForTerm(const ApacProjectReconciliationInput& in) const;
    double rateCommissionByClass(const ApacProjectReconciliationInput& in) const;
    double rateSurchargeForTerm(const ApacProjectReconciliationInput& in) const;
    double rateDiscountForPeril(const ApacProjectReconciliationInput& in) const;
    double rateDiscountForTerm(const ApacProjectReconciliationInput& in) const;
    double rateBrokerageByAge(const ApacProjectReconciliationInput& in) const;
    double rateExcess(const ApacProjectReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacProjectReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
