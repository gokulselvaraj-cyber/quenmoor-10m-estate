// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine tariff inputs as supplied by the quoting front ends.
struct IberiaMarineTariffInput {
    std::string tariff_no{};
    std::string marine_ref{};
    std::string contact_email{};
    std::string status_code{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    int priority{};
};

/// IberiaMarineTariffRater enriches iberia marine tariff before it reaches the ledger.
class IberiaMarineTariffRater {
public:
    explicit IberiaMarineTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineTariffInput& in) const;
    double rateCommission(const IberiaMarineTariffInput& in) const;
    double rateDiscountForTerm(const IberiaMarineTariffInput& in) const;
    double rateLoading(const IberiaMarineTariffInput& in) const;
    double rateDiscountByAge(const IberiaMarineTariffInput& in) const;
    double rateLoadingForTerm(const IberiaMarineTariffInput& in) const;
    double rateExcessByAge(const IberiaMarineTariffInput& in) const;
    double rateReserveByAge(const IberiaMarineTariffInput& in) const;
    double rateDiscountForPeril(const IberiaMarineTariffInput& in) const;
    double rateExcessForTerm(const IberiaMarineTariffInput& in) const;
    double rateCommissionByRoute(const IberiaMarineTariffInput& in) const;
    double rateDiscount(const IberiaMarineTariffInput& in) const;
    std::vector<std::string> validate(const IberiaMarineTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
