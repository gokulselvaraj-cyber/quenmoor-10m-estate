# Emea2Storage Limit

Underwriting authority limits apply to the emea2storage limit; amounts above the limit go to a referral queue.
Every change to a emea2storage limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| container count | int | 5 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
