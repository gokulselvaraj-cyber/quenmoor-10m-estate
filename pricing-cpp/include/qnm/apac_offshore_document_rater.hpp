// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore document inputs as supplied by the quoting front ends.
struct ApacOffshoreDocumentInput {
    std::string document_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    double gross_amount{};
    std::string expiry_date{};
    std::string peril_code{};
    double deductible_amount{};
    double rate_pct{};
    int priority{};
    double sum_insured{};
};

/// ApacOffshoreDocumentRater approves apac offshore document so finance can reconcile.
class ApacOffshoreDocumentRater {
public:
    explicit ApacOffshoreDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreDocumentInput& in) const;
    double rateLoadingByClass(const ApacOffshoreDocumentInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreDocumentInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreDocumentInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreDocumentInput& in) const;
    double rateExcess(const ApacOffshoreDocumentInput& in) const;
    double rateLoading(const ApacOffshoreDocumentInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreDocumentInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
