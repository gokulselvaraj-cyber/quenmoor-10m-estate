// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage reserve inputs as supplied by the quoting front ends.
struct IberiaStorageReserveInput {
    std::string reserve_no{};
    std::string storage_ref{};
    std::string status_code{};
    bool approved_flag{};
    bool lien_flag{};
    std::string settlement_date{};
    double gross_amount{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string contact_email{};
    int container_count{};
    std::string created_ts{};
    std::string surveyor_ref{};
};

/// IberiaStorageReserveRater enriches iberia storage reserve for the monthly bordereau.
class IberiaStorageReserveRater {
public:
    explicit IberiaStorageReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageReserveInput& in) const;
    double rateReserveByRoute(const IberiaStorageReserveInput& in) const;
    double rateDiscountForPeril(const IberiaStorageReserveInput& in) const;
    double rateLevyForPeril(const IberiaStorageReserveInput& in) const;
    double rateReserveForPeril(const IberiaStorageReserveInput& in) const;
    double rateReserveForTerm(const IberiaStorageReserveInput& in) const;
    double rateLoadingByClass(const IberiaStorageReserveInput& in) const;
    double rateReserve(const IberiaStorageReserveInput& in) const;
    double rateReserveByAge(const IberiaStorageReserveInput& in) const;
    double rateSurcharge(const IberiaStorageReserveInput& in) const;
    double rateExcessByRoute(const IberiaStorageReserveInput& in) const;
    double rateDiscountForTerm(const IberiaStorageReserveInput& in) const;
    double rateBrokerageForPeril(const IberiaStorageReserveInput& in) const;
    std::vector<std::string> validate(const IberiaStorageReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
