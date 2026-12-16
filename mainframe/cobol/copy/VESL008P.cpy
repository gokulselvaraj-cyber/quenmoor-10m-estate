      * ==================================================================
      * COPYBOOK : VESL008P - LIABILITY VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESL008P.
           05  VESL-REC-TYPE        PIC X(2).
           05  VESL-VESSEL-NO             PIC X(12).
           05  VESL-LIABILITY-REF         PIC X(16).
           05  VESL-VESSEL-NAME           PIC X(40).
           05  VESL-STATUS-CODE           PIC X(3).
           05  VESL-CREATED-BY            PIC X(12).
           05  VESL-PORT-OF-DISCHARGE     PIC X(5).
           05  VESL-COUNTRY-CODE          PIC X(2).
           05  VESL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESL-FILLER          PIC X(17).
