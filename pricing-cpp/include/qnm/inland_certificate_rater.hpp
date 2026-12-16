// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland certificate inputs as supplied by the quoting front ends.
struct InlandCertificateInput {
    std::string certificate_no{};
    std::string inland_ref{};
    std::string status_code{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string remarks{};
};

/// InlandCertificateRater recalculates inland certificate once the treaty year rolls over.
class InlandCertificateRater {
public:
    explicit InlandCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandCertificateInput& in) const;
    double rateLoading(const InlandCertificateInput& in) const;
    double rateLoadingByClass(const InlandCertificateInput& in) const;
    double rateLevyByClass(const InlandCertificateInput& in) const;
    double rateBrokerage(const InlandCertificateInput& in) const;
    double rateReserveForPeril(const InlandCertificateInput& in) const;
    double rateLevyForPeril(const InlandCertificateInput& in) const;
    double rateReserveByRoute(const InlandCertificateInput& in) const;
    double rateDiscountByRoute(const InlandCertificateInput& in) const;
    std::vector<std::string> validate(const InlandCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
