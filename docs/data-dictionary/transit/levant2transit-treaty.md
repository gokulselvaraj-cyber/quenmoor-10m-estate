# Levant2Transit Treaty

Finance reconciles the levant2transit treaty totals against the ledger at the end of each period.
Every change to a levant2transit treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| status code | code | 3 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
