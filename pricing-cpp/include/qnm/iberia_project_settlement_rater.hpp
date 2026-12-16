// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project settlement inputs as supplied by the quoting front ends.
struct IberiaProjectSettlementInput {
    std::string settlement_no{};
    std::string project_ref{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string effective_date{};
    double net_amount{};
    std::string treaty_ref{};
    int line_count{};
    double deductible_amount{};
    std::string status_code{};
    std::string updated_ts{};
};

/// IberiaProjectSettlementRater enriches iberia project settlement so finance can reconcile.
class IberiaProjectSettlementRater {
public:
    explicit IberiaProjectSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectSettlementInput& in) const;
    double rateLevyByClass(const IberiaProjectSettlementInput& in) const;
    double rateDiscountForPeril(const IberiaProjectSettlementInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectSettlementInput& in) const;
    double rateReserveByRoute(const IberiaProjectSettlementInput& in) const;
    double rateReserveByClass(const IberiaProjectSettlementInput& in) const;
    double rateExcessByAge(const IberiaProjectSettlementInput& in) const;
    double rateCommissionByRoute(const IberiaProjectSettlementInput& in) const;
    double rateExcessByClass(const IberiaProjectSettlementInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaProjectSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
