# Gulf Transit Hold

The nightly batch picks up open gulf transit hold records and carries them into the bordereau extract.
The gulf transit hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created by | str | 12 |
| country code | code | 2 |
| effective date | date | 8 |
| insured name | str | 60 |

Owner: Claims team.
