# Gulf1Storage Instalment

Underwriting authority limits apply to the gulf1storage instalment; amounts above the limit go to a referral queue.
Every change to a gulf1storage instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
