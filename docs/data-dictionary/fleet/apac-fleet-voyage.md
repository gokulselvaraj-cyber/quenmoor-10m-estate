# Apac Fleet Voyage

Finance reconciles the apac fleet voyage totals against the ledger at the end of each period.
The nightly batch picks up open apac fleet voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| status code | code | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Claims team.
