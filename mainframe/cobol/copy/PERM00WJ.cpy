      * ==================================================================
      * COPYBOOK : PERM00WJ - EMEA MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM00WJ.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(12).
           05  PERM-STATUS-CODE           PIC X(3).
           05  PERM-CREATED-BY            PIC X(12).
           05  PERM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERM-EXPIRY-DATE           PIC 9(8).
           05  PERM-EXPIRY-DATE-R REDEFINES PERM-EXPIRY-DATE.
               10  PERM-YYYY  PIC 9(4).
               10  PERM-MM    PIC 99.
               10  PERM-DD    PIC 99.
           05  PERM-PRIORITY              PIC S9(9) COMP.
           05  PERM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERM-TREATY-REF            PIC X(12).
           05  PERM-UPDATED-TS            PIC X(26).
           05  PERM-LINE-COUNT            PIC S9(9) COMP.
           05  PERM-VESSEL-NAME           PIC X(40).
           05  PERM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERM-BROKER-REF            PIC X(14).
           05  PERM-FILLER          PIC X(35).
