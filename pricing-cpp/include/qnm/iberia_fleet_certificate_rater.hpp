// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet certificate inputs as supplied by the quoting front ends.
struct IberiaFleetCertificateInput {
    std::string certificate_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    bool lien_flag{};
    std::string currency_code{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string voyage_ref{};
    int container_count{};
    int priority{};
    std::string remarks{};
    double gross_amount{};
};

/// IberiaFleetCertificateRater approves iberia fleet certificate so finance can reconcile.
class IberiaFleetCertificateRater {
public:
    explicit IberiaFleetCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetCertificateInput& in) const;
    double rateDiscountForPeril(const IberiaFleetCertificateInput& in) const;
    double rateExcessForPeril(const IberiaFleetCertificateInput& in) const;
    double rateLevy(const IberiaFleetCertificateInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetCertificateInput& in) const;
    double rateCommissionByRoute(const IberiaFleetCertificateInput& in) const;
    double rateLevyForPeril(const IberiaFleetCertificateInput& in) const;
    double rateReserveForPeril(const IberiaFleetCertificateInput& in) const;
    double rateExcessByRoute(const IberiaFleetCertificateInput& in) const;
    double rateReserveByClass(const IberiaFleetCertificateInput& in) const;
    double rateCommissionForTerm(const IberiaFleetCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaFleetCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
