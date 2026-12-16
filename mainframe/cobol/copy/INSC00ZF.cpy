      * ==================================================================
      * COPYBOOK : INSC00ZF - EMEA CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC00ZF.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-QUANTITY              PIC S9(9) COMP.
           05  INSC-CONTACT-EMAIL         PIC X(80).
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-REMARKS               PIC X(120).
           05  INSC-FILLER          PIC X(19).
