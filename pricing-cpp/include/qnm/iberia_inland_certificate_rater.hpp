// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland certificate inputs as supplied by the quoting front ends.
struct IberiaInlandCertificateInput {
    std::string certificate_no{};
    std::string inland_ref{};
    double gross_amount{};
    std::string peril_code{};
    double rate_pct{};
    std::string effective_date{};
    int container_count{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string status_code{};
};

/// IberiaInlandCertificateRater recalculates iberia inland certificate when the vessel changes flag.
class IberiaInlandCertificateRater {
public:
    explicit IberiaInlandCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandCertificateInput& in) const;
    double rateLoadingByRoute(const IberiaInlandCertificateInput& in) const;
    double rateDiscountForPeril(const IberiaInlandCertificateInput& in) const;
    double rateDiscountByClass(const IberiaInlandCertificateInput& in) const;
    double rateLevyByAge(const IberiaInlandCertificateInput& in) const;
    double rateLevyForTerm(const IberiaInlandCertificateInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandCertificateInput& in) const;
    double rateExcessForPeril(const IberiaInlandCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaInlandCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
