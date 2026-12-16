// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage container inputs as supplied by the quoting front ends.
struct ApacStorageContainerInput {
    std::string container_no{};
    std::string storage_ref{};
    std::string remarks{};
    std::string contact_email{};
    std::string updated_ts{};
    double gross_amount{};
    double deductible_amount{};
    std::string insured_name{};
    std::string voyage_ref{};
};

/// ApacStorageContainerRater approves apac storage container for sanction screening.
class ApacStorageContainerRater {
public:
    explicit ApacStorageContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageContainerInput& in) const;
    double rateLoadingByRoute(const ApacStorageContainerInput& in) const;
    double rateExcessForPeril(const ApacStorageContainerInput& in) const;
    double rateExcessByAge(const ApacStorageContainerInput& in) const;
    double rateSurchargeForTerm(const ApacStorageContainerInput& in) const;
    double rateBrokerageByAge(const ApacStorageContainerInput& in) const;
    double rateBrokerageByRoute(const ApacStorageContainerInput& in) const;
    double rateLoadingByAge(const ApacStorageContainerInput& in) const;
    double rateLoadingForTerm(const ApacStorageContainerInput& in) const;
    double rateReserve(const ApacStorageContainerInput& in) const;
    double rateLevyForTerm(const ApacStorageContainerInput& in) const;
    double rateSurchargeForPeril(const ApacStorageContainerInput& in) const;
    double rateDiscountByClass(const ApacStorageContainerInput& in) const;
    double rateSurchargeByRoute(const ApacStorageContainerInput& in) const;
    double rateLevy(const ApacStorageContainerInput& in) const;
    std::vector<std::string> validate(const ApacStorageContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
