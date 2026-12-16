// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project certificate inputs as supplied by the quoting front ends.
struct ApacProjectCertificateInput {
    std::string certificate_no{};
    std::string project_ref{};
    bool approved_flag{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string effective_date{};
    bool lien_flag{};
    std::string remarks{};
    std::string insured_name{};
    double gross_amount{};
    bool cancelled_flag{};
};

/// ApacProjectCertificateRater extracts apac project certificate when the vessel changes flag.
class ApacProjectCertificateRater {
public:
    explicit ApacProjectCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectCertificateInput& in) const;
    double rateLevyForTerm(const ApacProjectCertificateInput& in) const;
    double rateLevy(const ApacProjectCertificateInput& in) const;
    double rateSurcharge(const ApacProjectCertificateInput& in) const;
    double rateBrokerageByAge(const ApacProjectCertificateInput& in) const;
    double rateLevyByRoute(const ApacProjectCertificateInput& in) const;
    double rateLevyByClass(const ApacProjectCertificateInput& in) const;
    double rateExcessByRoute(const ApacProjectCertificateInput& in) const;
    double rateBrokerage(const ApacProjectCertificateInput& in) const;
    double rateSurchargeByAge(const ApacProjectCertificateInput& in) const;
    double rateCommission(const ApacProjectCertificateInput& in) const;
    double rateSurchargeByRoute(const ApacProjectCertificateInput& in) const;
    std::vector<std::string> validate(const ApacProjectCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
