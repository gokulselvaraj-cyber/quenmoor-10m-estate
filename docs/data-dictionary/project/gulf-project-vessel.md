# Gulf Project Vessel

Underwriting authority limits apply to the gulf project vessel; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf project vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| remarks | str | 120 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.
