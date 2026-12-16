# Iberia Storage Salvage

Underwriting authority limits apply to the iberia storage salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia storage salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| line count | int | 5 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Reinsurance team.
