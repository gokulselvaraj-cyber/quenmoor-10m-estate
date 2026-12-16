      * ==================================================================
      * COPYBOOK : CLAC01EU - APAC CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC01EU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(12).
           05  CLAC-REMARKS               PIC X(120).
           05  CLAC-LINE-COUNT            PIC S9(9) COMP.
           05  CLAC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAC-PRIORITY              PIC S9(9) COMP.
           05  CLAC-BROKER-REF            PIC X(14).
           05  CLAC-COUNTRY-CODE          PIC X(2).
           05  CLAC-SURVEYOR-REF          PIC X(12).
           05  CLAC-TREATY-REF            PIC X(12).
           05  CLAC-FILLER          PIC X(22).
