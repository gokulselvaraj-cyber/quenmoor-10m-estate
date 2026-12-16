// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore certificate inputs as supplied by the quoting front ends.
struct ApacOffshoreCertificateInput {
    std::string certificate_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string settlement_date{};
    double net_amount{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string port_of_discharge{};
    int priority{};
    std::string peril_code{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string voyage_ref{};
};

/// ApacOffshoreCertificateRater validates apac offshore certificate for sanction screening.
class ApacOffshoreCertificateRater {
public:
    explicit ApacOffshoreCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreCertificateInput& in) const;
    double rateDiscount(const ApacOffshoreCertificateInput& in) const;
    double rateReserve(const ApacOffshoreCertificateInput& in) const;
    double rateBrokerageForTerm(const ApacOffshoreCertificateInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreCertificateInput& in) const;
    double rateBrokerage(const ApacOffshoreCertificateInput& in) const;
    double rateSurcharge(const ApacOffshoreCertificateInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreCertificateInput& in) const;
    double rateReserveForPeril(const ApacOffshoreCertificateInput& in) const;
    double rateLoading(const ApacOffshoreCertificateInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
