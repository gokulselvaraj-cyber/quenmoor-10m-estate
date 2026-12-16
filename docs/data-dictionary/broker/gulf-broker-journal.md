# Gulf Broker Journal

The nightly batch picks up open gulf broker journal records and carries them into the bordereau extract.
Finance reconciles the gulf broker journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| settlement date | date | 8 |

Owner: Claims team.
