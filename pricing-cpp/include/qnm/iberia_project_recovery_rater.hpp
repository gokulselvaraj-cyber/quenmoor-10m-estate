// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project recovery inputs as supplied by the quoting front ends.
struct IberiaProjectRecoveryInput {
    std::string recovery_no{};
    std::string project_ref{};
    std::string country_code{};
    double net_amount{};
    int quantity{};
    double gross_amount{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string status_code{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string updated_ts{};
};

/// IberiaProjectRecoveryRater recalculates iberia project recovery for the monthly bordereau.
class IberiaProjectRecoveryRater {
public:
    explicit IberiaProjectRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectRecoveryInput& in) const;
    double rateDiscountForPeril(const IberiaProjectRecoveryInput& in) const;
    double rateExcessForPeril(const IberiaProjectRecoveryInput& in) const;
    double rateDiscount(const IberiaProjectRecoveryInput& in) const;
    double rateBrokerageForTerm(const IberiaProjectRecoveryInput& in) const;
    double rateExcessByRoute(const IberiaProjectRecoveryInput& in) const;
    double rateDiscountForTerm(const IberiaProjectRecoveryInput& in) const;
    double rateLevyForTerm(const IberiaProjectRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaProjectRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
