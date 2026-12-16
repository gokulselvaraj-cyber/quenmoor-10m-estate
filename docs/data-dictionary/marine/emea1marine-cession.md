# Emea1Marine Cession

The nightly batch picks up open emea1marine cession records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1marine cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| updated ts | ts | 26 |
| priority | int | 3 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
