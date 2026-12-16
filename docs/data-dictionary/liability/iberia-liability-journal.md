# Iberia Liability Journal

Finance reconciles the iberia liability journal totals against the ledger at the end of each period.
The nightly batch picks up open iberia liability journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| country code | code | 2 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
