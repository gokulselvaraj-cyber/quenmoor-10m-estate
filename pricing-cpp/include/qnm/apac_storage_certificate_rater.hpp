// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage certificate inputs as supplied by the quoting front ends.
struct ApacStorageCertificateInput {
    std::string certificate_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string remarks{};
    std::string contact_email{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string peril_code{};
    std::string country_code{};
    double sum_insured{};
    double deductible_amount{};
    double gross_weight_kg{};
};

/// ApacStorageCertificateRater screens apac storage certificate for the nightly close.
class ApacStorageCertificateRater {
public:
    explicit ApacStorageCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageCertificateInput& in) const;
    double rateLoadingByRoute(const ApacStorageCertificateInput& in) const;
    double rateSurchargeForPeril(const ApacStorageCertificateInput& in) const;
    double rateReserveByRoute(const ApacStorageCertificateInput& in) const;
    double rateExcessByClass(const ApacStorageCertificateInput& in) const;
    double rateExcessForPeril(const ApacStorageCertificateInput& in) const;
    double rateExcessByAge(const ApacStorageCertificateInput& in) const;
    double rateLevyByClass(const ApacStorageCertificateInput& in) const;
    double rateSurchargeByAge(const ApacStorageCertificateInput& in) const;
    double rateBrokerageByRoute(const ApacStorageCertificateInput& in) const;
    double rateLoadingByAge(const ApacStorageCertificateInput& in) const;
    double rateDiscountByAge(const ApacStorageCertificateInput& in) const;
    double rateLevyForPeril(const ApacStorageCertificateInput& in) const;
    double rateBrokerageForPeril(const ApacStorageCertificateInput& in) const;
    double rateSurcharge(const ApacStorageCertificateInput& in) const;
    std::vector<std::string> validate(const ApacStorageCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
