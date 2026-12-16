# Baltic1Broker Depot

Underwriting authority limits apply to the baltic1broker depot; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1broker depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 12 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Claims team.
