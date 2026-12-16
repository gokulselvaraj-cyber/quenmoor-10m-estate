# Emea2Hull Statement

Finance reconciles the emea2hull statement totals against the ledger at the end of each period.
Every change to a emea2hull statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Claims team.
