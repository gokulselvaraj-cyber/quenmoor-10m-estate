// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance instalment inputs as supplied by the quoting front ends.
struct ApacReinsuranceInstalmentInput {
    std::string instalment_no{};
    std::string reinsurance_ref{};
    std::string cargo_class{};
    bool approved_flag{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string country_code{};
    std::string peril_code{};
};

/// ApacReinsuranceInstalmentRater reports on apac reinsurance instalment for the monthly bordereau.
class ApacReinsuranceInstalmentRater {
public:
    explicit ApacReinsuranceInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceInstalmentInput& in) const;
    double rateExcessForPeril(const ApacReinsuranceInstalmentInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceInstalmentInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceInstalmentInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceInstalmentInput& in) const;
    double rateExcess(const ApacReinsuranceInstalmentInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceInstalmentInput& in) const;
    double rateLevyByClass(const ApacReinsuranceInstalmentInput& in) const;
    double rateDiscount(const ApacReinsuranceInstalmentInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceInstalmentInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceInstalmentInput& in) const;
    double rateCommissionForTerm(const ApacReinsuranceInstalmentInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
