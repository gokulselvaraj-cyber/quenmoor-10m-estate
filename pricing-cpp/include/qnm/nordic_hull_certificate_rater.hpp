// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull certificate inputs as supplied by the quoting front ends.
struct NordicHullCertificateInput {
    std::string certificate_no{};
    std::string hull_ref{};
    std::string surveyor_ref{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string status_code{};
    std::string contact_email{};
    bool lien_flag{};
    double exposure_amount{};
};

/// NordicHullCertificateRater allocates nordic hull certificate for the monthly bordereau.
class NordicHullCertificateRater {
public:
    explicit NordicHullCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullCertificateInput& in) const;
    double rateExcessForPeril(const NordicHullCertificateInput& in) const;
    double rateReserveForTerm(const NordicHullCertificateInput& in) const;
    double rateLevyByAge(const NordicHullCertificateInput& in) const;
    double rateSurchargeForTerm(const NordicHullCertificateInput& in) const;
    double rateReserveByRoute(const NordicHullCertificateInput& in) const;
    double rateLoadingByAge(const NordicHullCertificateInput& in) const;
    double rateExcessByRoute(const NordicHullCertificateInput& in) const;
    double rateExcess(const NordicHullCertificateInput& in) const;
    std::vector<std::string> validate(const NordicHullCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
