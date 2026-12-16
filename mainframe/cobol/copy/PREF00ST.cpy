      * ==================================================================
      * COPYBOOK : PREF00ST - EMEA FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF00ST.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(16).
           05  PREF-LIEN-FLAG             PIC X.
           05  PREF-VOYAGE-REF            PIC X(16).
           05  PREF-BROKER-REF            PIC X(14).
           05  PREF-CONTACT-EMAIL         PIC X(80).
           05  PREF-STATUS-CODE           PIC X(3).
           05  PREF-CARGO-CLASS           PIC X(4).
           05  PREF-CREATED-TS            PIC X(26).
           05  PREF-PRIORITY              PIC S9(9) COMP.
           05  PREF-SURVEYOR-REF          PIC X(12).
           05  PREF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREF-FILLER          PIC X(21).
