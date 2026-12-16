// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability retrocession inputs as supplied by the quoting front ends.
struct IberiaLiabilityRetrocessionInput {
    std::string retrocession_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    int priority{};
    double sum_insured{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string peril_code{};
};

/// IberiaLiabilityRetrocessionRater enriches iberia liability retrocession for sanction screening.
class IberiaLiabilityRetrocessionRater {
public:
    explicit IberiaLiabilityRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityRetrocessionInput& in) const;
    double rateDiscountByClass(const IberiaLiabilityRetrocessionInput& in) const;
    double rateLoadingByAge(const IberiaLiabilityRetrocessionInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilityRetrocessionInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityRetrocessionInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityRetrocessionInput& in) const;
    double rateLevyByClass(const IberiaLiabilityRetrocessionInput& in) const;
    double rateLevyByAge(const IberiaLiabilityRetrocessionInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityRetrocessionInput& in) const;
    double rateExcess(const IberiaLiabilityRetrocessionInput& in) const;
    double rateSurcharge(const IberiaLiabilityRetrocessionInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
