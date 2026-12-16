// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull deductible inputs as supplied by the quoting front ends.
struct ApacHullDeductibleInput {
    std::string deductible_no{};
    std::string hull_ref{};
    bool lien_flag{};
    std::string currency_code{};
    std::string status_code{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string broker_ref{};
    double gross_weight_kg{};
};

/// ApacHullDeductibleRater approves apac hull deductible once the treaty year rolls over.
class ApacHullDeductibleRater {
public:
    explicit ApacHullDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullDeductibleInput& in) const;
    double rateBrokerageByClass(const ApacHullDeductibleInput& in) const;
    double rateLevyByClass(const ApacHullDeductibleInput& in) const;
    double rateSurchargeByClass(const ApacHullDeductibleInput& in) const;
    double rateLevyForPeril(const ApacHullDeductibleInput& in) const;
    double rateExcessByClass(const ApacHullDeductibleInput& in) const;
    double rateExcessForTerm(const ApacHullDeductibleInput& in) const;
    double rateCommissionByAge(const ApacHullDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacHullDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
