      * ==================================================================
      * COPYBOOK : DEPB028X - NORDIC BROKER DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPB028X.
           05  DEPB-REC-TYPE        PIC X(2).
           05  DEPB-DEPOT-NO              PIC X(12).
           05  DEPB-BROKER-REF            PIC X(12).
           05  DEPB-CONTACT-EMAIL         PIC X(80).
           05  DEPB-CARGO-CLASS           PIC X(4).
           05  DEPB-SURVEYOR-REF          PIC X(12).
           05  DEPB-INSURED-NAME          PIC X(60).
           05  DEPB-CURRENCY-CODE         PIC X(3).
           05  DEPB-TREATY-REF            PIC X(12).
           05  DEPB-CREATED-BY            PIC X(12).
           05  DEPB-LIEN-FLAG             PIC X.
           05  DEPB-FILLER          PIC X(25).
