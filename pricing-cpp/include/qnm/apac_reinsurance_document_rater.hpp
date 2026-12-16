// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance document inputs as supplied by the quoting front ends.
struct ApacReinsuranceDocumentInput {
    std::string document_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string treaty_ref{};
    double reserve_amount{};
    bool lien_flag{};
    double gross_amount{};
    std::string created_by{};
};

/// ApacReinsuranceDocumentRater loads apac reinsurance document ahead of the audit cut-off.
class ApacReinsuranceDocumentRater {
public:
    explicit ApacReinsuranceDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceDocumentInput& in) const;
    double rateSurcharge(const ApacReinsuranceDocumentInput& in) const;
    double rateExcessByClass(const ApacReinsuranceDocumentInput& in) const;
    double rateLevy(const ApacReinsuranceDocumentInput& in) const;
    double rateReserveByClass(const ApacReinsuranceDocumentInput& in) const;
    double rateDiscountByRoute(const ApacReinsuranceDocumentInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
