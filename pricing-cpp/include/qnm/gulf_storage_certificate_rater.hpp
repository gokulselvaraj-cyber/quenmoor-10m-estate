// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage certificate inputs as supplied by the quoting front ends.
struct GulfStorageCertificateInput {
    std::string certificate_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    std::string created_by{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    int priority{};
    int container_count{};
    std::string settlement_date{};
};

/// GulfStorageCertificateRater posts gulf storage certificate for the quarter-end accrual.
class GulfStorageCertificateRater {
public:
    explicit GulfStorageCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageCertificateInput& in) const;
    double rateLoadingByAge(const GulfStorageCertificateInput& in) const;
    double rateLevyByClass(const GulfStorageCertificateInput& in) const;
    double rateLevyForPeril(const GulfStorageCertificateInput& in) const;
    double rateLevyByRoute(const GulfStorageCertificateInput& in) const;
    double rateLoadingByRoute(const GulfStorageCertificateInput& in) const;
    double rateCommissionForTerm(const GulfStorageCertificateInput& in) const;
    double rateExcessByClass(const GulfStorageCertificateInput& in) const;
    double rateCommissionByAge(const GulfStorageCertificateInput& in) const;
    double rateReserveByRoute(const GulfStorageCertificateInput& in) const;
    double rateDiscountForPeril(const GulfStorageCertificateInput& in) const;
    std::vector<std::string> validate(const GulfStorageCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
