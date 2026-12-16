// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project payment inputs as supplied by the quoting front ends.
struct IberiaProjectPaymentInput {
    std::string payment_no{};
    std::string project_ref{};
    std::string status_code{};
    double gross_amount{};
    double gross_weight_kg{};
    bool approved_flag{};
    double tax_amount{};
    bool lien_flag{};
    int line_count{};
    std::string remarks{};
    std::string cargo_class{};
};

/// IberiaProjectPaymentRater allocates iberia project payment for the quarter-end accrual.
class IberiaProjectPaymentRater {
public:
    explicit IberiaProjectPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectPaymentInput& in) const;
    double rateExcess(const IberiaProjectPaymentInput& in) const;
    double rateSurchargeByAge(const IberiaProjectPaymentInput& in) const;
    double rateDiscountByAge(const IberiaProjectPaymentInput& in) const;
    double rateReserveByRoute(const IberiaProjectPaymentInput& in) const;
    double rateBrokerageByAge(const IberiaProjectPaymentInput& in) const;
    double rateLevyForPeril(const IberiaProjectPaymentInput& in) const;
    std::vector<std::string> validate(const IberiaProjectPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
