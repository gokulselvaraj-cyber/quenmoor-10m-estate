// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project carrier inputs as supplied by the quoting front ends.
struct IberiaProjectCarrierInput {
    std::string carrier_no{};
    std::string project_ref{};
    std::string created_ts{};
    bool approved_flag{};
    std::string created_by{};
    int container_count{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string effective_date{};
};

/// IberiaProjectCarrierRater reports on iberia project carrier before it reaches the ledger.
class IberiaProjectCarrierRater {
public:
    explicit IberiaProjectCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectCarrierInput& in) const;
    double rateReserveForPeril(const IberiaProjectCarrierInput& in) const;
    double rateReserveByRoute(const IberiaProjectCarrierInput& in) const;
    double rateCommissionForTerm(const IberiaProjectCarrierInput& in) const;
    double rateLevyForPeril(const IberiaProjectCarrierInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectCarrierInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectCarrierInput& in) const;
    double rateLoading(const IberiaProjectCarrierInput& in) const;
    double rateDiscountForTerm(const IberiaProjectCarrierInput& in) const;
    double rateSurchargeByClass(const IberiaProjectCarrierInput& in) const;
    double rateLoadingForTerm(const IberiaProjectCarrierInput& in) const;
    double rateLevyByClass(const IberiaProjectCarrierInput& in) const;
    double rateCommissionByClass(const IberiaProjectCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaProjectCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
