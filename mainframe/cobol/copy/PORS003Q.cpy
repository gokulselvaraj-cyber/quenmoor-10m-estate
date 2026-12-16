      * ==================================================================
      * COPYBOOK : PORS003Q - STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS003Q.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(12).
           05  PORS-COUNTRY-CODE          PIC X(2).
           05  PORS-UPDATED-TS            PIC X(26).
           05  PORS-CREATED-BY            PIC X(12).
           05  PORS-CARGO-CLASS           PIC X(4).
           05  PORS-QUANTITY              PIC S9(9) COMP.
           05  PORS-CONTACT-EMAIL         PIC X(80).
           05  PORS-SURVEYOR-REF          PIC X(12).
           05  PORS-TREATY-REF            PIC X(12).
           05  PORS-INSURED-NAME          PIC X(60).
           05  PORS-VOYAGE-REF            PIC X(16).
           05  PORS-FILLER          PIC X(30).
