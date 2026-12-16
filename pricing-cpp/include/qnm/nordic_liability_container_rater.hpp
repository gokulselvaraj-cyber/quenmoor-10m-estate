// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability container inputs as supplied by the quoting front ends.
struct NordicLiabilityContainerInput {
    std::string container_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string vessel_name{};
    bool lien_flag{};
    double gross_weight_kg{};
    double deductible_amount{};
};

/// NordicLiabilityContainerRater validates nordic liability container for sanction screening.
class NordicLiabilityContainerRater {
public:
    explicit NordicLiabilityContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityContainerInput& in) const;
    double rateBrokerageForTerm(const NordicLiabilityContainerInput& in) const;
    double rateLevyByAge(const NordicLiabilityContainerInput& in) const;
    double rateCommission(const NordicLiabilityContainerInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityContainerInput& in) const;
    double rateCommissionByRoute(const NordicLiabilityContainerInput& in) const;
    double rateExcessByAge(const NordicLiabilityContainerInput& in) const;
    double rateSurchargeByAge(const NordicLiabilityContainerInput& in) const;
    double rateLoadingByClass(const NordicLiabilityContainerInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
