# Emea2Broker Cession

The nightly batch picks up open emea2broker cession records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2broker cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| priority | int | 3 |
| lien flag | bool | 1 |
| container count | int | 5 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| created by | str | 12 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
