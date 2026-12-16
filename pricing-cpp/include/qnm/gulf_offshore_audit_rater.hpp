// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore audit inputs as supplied by the quoting front ends.
struct GulfOffshoreAuditInput {
    std::string audit_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    std::string created_ts{};
    std::string created_by{};
    std::string cargo_class{};
    std::string broker_ref{};
    bool lien_flag{};
    double rate_pct{};
    double gross_weight_kg{};
    int container_count{};
    std::string vessel_name{};
    double gross_amount{};
};

/// GulfOffshoreAuditRater extracts gulf offshore audit once the treaty year rolls over.
class GulfOffshoreAuditRater {
public:
    explicit GulfOffshoreAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreAuditInput& in) const;
    double rateReserveForPeril(const GulfOffshoreAuditInput& in) const;
    double rateDiscountForPeril(const GulfOffshoreAuditInput& in) const;
    double rateReserveByRoute(const GulfOffshoreAuditInput& in) const;
    double rateLevy(const GulfOffshoreAuditInput& in) const;
    double rateSurchargeByAge(const GulfOffshoreAuditInput& in) const;
    double rateReserve(const GulfOffshoreAuditInput& in) const;
    double rateLoadingByRoute(const GulfOffshoreAuditInput& in) const;
    double rateBrokerageForPeril(const GulfOffshoreAuditInput& in) const;
    double rateLoadingForPeril(const GulfOffshoreAuditInput& in) const;
    double rateSurchargeByClass(const GulfOffshoreAuditInput& in) const;
    double rateExcessByAge(const GulfOffshoreAuditInput& in) const;
    double rateLevyForTerm(const GulfOffshoreAuditInput& in) const;
    double rateLoadingForTerm(const GulfOffshoreAuditInput& in) const;
    double rateDiscountByAge(const GulfOffshoreAuditInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
