# Emea1Fleet Voyage

The nightly batch picks up open emea1fleet voyage records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1fleet voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 16 |
| contact email | str | 80 |
| broker ref | str | 14 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| priority | int | 3 |
| effective date | date | 8 |

Owner: Finance team.
