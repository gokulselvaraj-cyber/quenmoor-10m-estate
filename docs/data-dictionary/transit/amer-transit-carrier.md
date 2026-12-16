# Amer Transit Carrier

Every change to a amer transit carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer transit carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| effective date | date | 8 |
| status code | code | 3 |
| line count | int | 5 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| container count | int | 5 |
| created by | str | 12 |
| approved flag | bool | 1 |

Owner: Claims team.
