# Emea Inland Rate

The nightly batch picks up open emea inland rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea inland rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| created ts | ts | 26 |
| status code | code | 3 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |
| tax amount | dec | 13 |
| created by | str | 12 |
| line count | int | 5 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| cargo class | code | 4 |

Owner: Claims team.
