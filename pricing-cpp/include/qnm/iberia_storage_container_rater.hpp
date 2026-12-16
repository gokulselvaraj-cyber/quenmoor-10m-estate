// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage container inputs as supplied by the quoting front ends.
struct IberiaStorageContainerInput {
    std::string container_no{};
    std::string storage_ref{};
    double net_amount{};
    double tax_amount{};
    std::string peril_code{};
    std::string contact_email{};
    std::string updated_ts{};
    int quantity{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string insured_name{};
    std::string port_of_loading{};
    double reserve_amount{};
};

/// IberiaStorageContainerRater enriches iberia storage container for sanction screening.
class IberiaStorageContainerRater {
public:
    explicit IberiaStorageContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageContainerInput& in) const;
    double rateDiscountForPeril(const IberiaStorageContainerInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageContainerInput& in) const;
    double rateBrokerageByClass(const IberiaStorageContainerInput& in) const;
    double rateExcessByAge(const IberiaStorageContainerInput& in) const;
    double rateSurchargeByAge(const IberiaStorageContainerInput& in) const;
    std::vector<std::string> validate(const IberiaStorageContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
