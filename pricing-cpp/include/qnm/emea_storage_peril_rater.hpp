// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage peril inputs as supplied by the quoting front ends.
struct EmeaStoragePerilInput {
    std::string peril_no{};
    std::string storage_ref{};
    double sum_insured{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string status_code{};
};

/// EmeaStoragePerilRater archives emea storage peril for sanction screening.
class EmeaStoragePerilRater {
public:
    explicit EmeaStoragePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStoragePerilInput& in) const;
    double rateLoadingByClass(const EmeaStoragePerilInput& in) const;
    double rateSurchargeForPeril(const EmeaStoragePerilInput& in) const;
    double rateLevyByClass(const EmeaStoragePerilInput& in) const;
    double rateSurchargeByClass(const EmeaStoragePerilInput& in) const;
    double rateReserveByAge(const EmeaStoragePerilInput& in) const;
    double rateReserve(const EmeaStoragePerilInput& in) const;
    double rateExcess(const EmeaStoragePerilInput& in) const;
    double rateCommissionForPeril(const EmeaStoragePerilInput& in) const;
    double rateReserveForPeril(const EmeaStoragePerilInput& in) const;
    double rateDiscountByAge(const EmeaStoragePerilInput& in) const;
    double rateDiscountByRoute(const EmeaStoragePerilInput& in) const;
    double rateCommissionByRoute(const EmeaStoragePerilInput& in) const;
    double rateSurcharge(const EmeaStoragePerilInput& in) const;
    std::vector<std::string> validate(const EmeaStoragePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
