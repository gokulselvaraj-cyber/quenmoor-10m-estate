      * ==================================================================
      * COPYBOOK : HOLO06OZ - NORDIC1OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO06OZ.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(16).
           05  HOLO-BROKER-REF            PIC X(14).
           05  HOLO-REMARKS               PIC X(120).
           05  HOLO-CONTACT-EMAIL         PIC X(80).
           05  HOLO-CURRENCY-CODE         PIC X(3).
           05  HOLO-SURVEYOR-REF          PIC X(12).
           05  HOLO-INSURED-NAME          PIC X(60).
           05  HOLO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLO-FILLER          PIC X(27).
