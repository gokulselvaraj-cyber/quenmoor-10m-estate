// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project settlement inputs as supplied by the quoting front ends.
struct ApacProjectSettlementInput {
    std::string settlement_no{};
    std::string project_ref{};
    double reserve_amount{};
    double gross_amount{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string peril_code{};
    std::string remarks{};
    std::string status_code{};
    std::string effective_date{};
    double tax_amount{};
};

/// ApacProjectSettlementRater reconciles apac project settlement once the treaty year rolls over.
class ApacProjectSettlementRater {
public:
    explicit ApacProjectSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectSettlementInput& in) const;
    double rateCommissionForTerm(const ApacProjectSettlementInput& in) const;
    double rateSurchargeByClass(const ApacProjectSettlementInput& in) const;
    double rateSurchargeByAge(const ApacProjectSettlementInput& in) const;
    double rateBrokerageForPeril(const ApacProjectSettlementInput& in) const;
    double rateLevyForTerm(const ApacProjectSettlementInput& in) const;
    double rateSurchargeForTerm(const ApacProjectSettlementInput& in) const;
    double rateCommissionForPeril(const ApacProjectSettlementInput& in) const;
    double rateExcess(const ApacProjectSettlementInput& in) const;
    std::vector<std::string> validate(const ApacProjectSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
