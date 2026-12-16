// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine treaty inputs as supplied by the quoting front ends.
struct IberiaMarineTreatyInput {
    std::string treaty_no{};
    std::string marine_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    int container_count{};
    std::string treaty_ref{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string voyage_ref{};
};

/// IberiaMarineTreatyRater loads iberia marine treaty before it reaches the ledger.
class IberiaMarineTreatyRater {
public:
    explicit IberiaMarineTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineTreatyInput& in) const;
    double rateReserveByClass(const IberiaMarineTreatyInput& in) const;
    double rateSurchargeByRoute(const IberiaMarineTreatyInput& in) const;
    double rateBrokerageByClass(const IberiaMarineTreatyInput& in) const;
    double rateLevyForTerm(const IberiaMarineTreatyInput& in) const;
    double rateReserveByRoute(const IberiaMarineTreatyInput& in) const;
    double rateDiscount(const IberiaMarineTreatyInput& in) const;
    double rateReserveByAge(const IberiaMarineTreatyInput& in) const;
    double rateReserveForTerm(const IberiaMarineTreatyInput& in) const;
    double rateExcessForPeril(const IberiaMarineTreatyInput& in) const;
    double rateSurcharge(const IberiaMarineTreatyInput& in) const;
    double rateLevyByClass(const IberiaMarineTreatyInput& in) const;
    double rateBrokerageForTerm(const IberiaMarineTreatyInput& in) const;
    double rateCommissionForPeril(const IberiaMarineTreatyInput& in) const;
    double rateDiscountByAge(const IberiaMarineTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaMarineTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
