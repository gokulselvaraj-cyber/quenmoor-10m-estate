// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland renewal inputs as supplied by the quoting front ends.
struct InlandRenewalInput {
    std::string renewal_no{};
    std::string inland_ref{};
    double deductible_amount{};
    std::string remarks{};
    std::string peril_code{};
    std::string broker_ref{};
    double sum_insured{};
    double tax_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string created_ts{};
    bool lien_flag{};
    double net_amount{};
    std::string insured_name{};
};

/// InlandRenewalRater posts inland renewal once the treaty year rolls over.
class InlandRenewalRater {
public:
    explicit InlandRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandRenewalInput& in) const;
    double rateSurchargeByRoute(const InlandRenewalInput& in) const;
    double rateSurchargeByAge(const InlandRenewalInput& in) const;
    double rateLoadingByAge(const InlandRenewalInput& in) const;
    double rateExcessByClass(const InlandRenewalInput& in) const;
    double rateLevyByAge(const InlandRenewalInput& in) const;
    double rateLevyForPeril(const InlandRenewalInput& in) const;
    double rateReserveByAge(const InlandRenewalInput& in) const;
    double rateCommissionByClass(const InlandRenewalInput& in) const;
    double rateReserveByRoute(const InlandRenewalInput& in) const;
    double rateLevyByRoute(const InlandRenewalInput& in) const;
    std::vector<std::string> validate(const InlandRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
