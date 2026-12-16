# Apac1Transit Salvage

Underwriting authority limits apply to the apac1transit salvage; amounts above the limit go to a referral queue.
Finance reconciles the apac1transit salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 16 |
| created by | str | 12 |
| broker ref | str | 14 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |
| remarks | str | 120 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |

Owner: Reinsurance team.
