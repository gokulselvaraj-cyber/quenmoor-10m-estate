# Emea1Reinsurance Manifest

Underwriting authority limits apply to the emea1reinsurance manifest; amounts above the limit go to a referral queue.
Every change to a emea1reinsurance manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 10 |
| contact email | str | 80 |
| status code | code | 3 |
| vessel name | str | 40 |
| peril code | code | 4 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
