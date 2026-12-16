// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore deductible inputs as supplied by the quoting front ends.
struct ApacOffshoreDeductibleInput {
    std::string deductible_no{};
    std::string offshore_ref{};
    std::string expiry_date{};
    int priority{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string status_code{};
    int container_count{};
    std::string voyage_ref{};
    double gross_amount{};
    double net_amount{};
    double tax_amount{};
    std::string broker_ref{};
};

/// ApacOffshoreDeductibleRater reconciles apac offshore deductible before it reaches the ledger.
class ApacOffshoreDeductibleRater {
public:
    explicit ApacOffshoreDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreDeductibleInput& in) const;
    double rateReserveByAge(const ApacOffshoreDeductibleInput& in) const;
    double rateLoading(const ApacOffshoreDeductibleInput& in) const;
    double rateReserveByRoute(const ApacOffshoreDeductibleInput& in) const;
    double rateReserveForTerm(const ApacOffshoreDeductibleInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreDeductibleInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreDeductibleInput& in) const;
    double rateLoadingByAge(const ApacOffshoreDeductibleInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreDeductibleInput& in) const;
    double rateSurcharge(const ApacOffshoreDeductibleInput& in) const;
    double rateReserveByClass(const ApacOffshoreDeductibleInput& in) const;
    double rateExcessForPeril(const ApacOffshoreDeductibleInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreDeductibleInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
