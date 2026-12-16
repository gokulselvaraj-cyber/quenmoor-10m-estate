      * ==================================================================
      * COPYBOOK : VESL00SP - EMEA LIABILITY VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESL00SP.
           05  VESL-REC-TYPE        PIC X(2).
           05  VESL-VESSEL-NO             PIC X(12).
           05  VESL-LIABILITY-REF         PIC X(16).
           05  VESL-LIEN-FLAG             PIC X.
           05  VESL-TREATY-REF            PIC X(12).
           05  VESL-CANCELLED-FLAG        PIC X.
           05  VESL-QUANTITY              PIC S9(9) COMP.
           05  VESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESL-VESSEL-NAME           PIC X(40).
           05  VESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESL-EXPIRY-DATE           PIC 9(8).
           05  VESL-EXPIRY-DATE-R REDEFINES VESL-EXPIRY-DATE.
               10  VESL-YYYY  PIC 9(4).
               10  VESL-MM    PIC 99.
               10  VESL-DD    PIC 99.
           05  VESL-FILLER          PIC X(17).
