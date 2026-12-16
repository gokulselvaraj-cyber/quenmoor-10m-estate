// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage coverage inputs as supplied by the quoting front ends.
struct IberiaStorageCoverageInput {
    std::string coverage_no{};
    std::string storage_ref{};
    std::string contact_email{};
    int priority{};
    std::string created_by{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string peril_code{};
    double net_amount{};
    double tax_amount{};
};

/// IberiaStorageCoverageRater re-rates iberia storage coverage once the treaty year rolls over.
class IberiaStorageCoverageRater {
public:
    explicit IberiaStorageCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageCoverageInput& in) const;
    double rateDiscountForPeril(const IberiaStorageCoverageInput& in) const;
    double rateExcessByAge(const IberiaStorageCoverageInput& in) const;
    double rateReserveForPeril(const IberiaStorageCoverageInput& in) const;
    double rateLoadingForTerm(const IberiaStorageCoverageInput& in) const;
    double rateReserveByAge(const IberiaStorageCoverageInput& in) const;
    double rateDiscountByClass(const IberiaStorageCoverageInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaStorageCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
