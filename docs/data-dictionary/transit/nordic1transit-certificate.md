# Nordic1Transit Certificate

Finance reconciles the nordic1transit certificate totals against the ledger at the end of each period.
The nightly batch picks up open nordic1transit certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Reinsurance team.
