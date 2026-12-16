<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-ledger-detail: liability ledger for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Ledger" />
</jsp:include>
<div class="qnm-page qnm-liability-ledger">
  <h1>Liability Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Liability ref</th>
      <th>Remarks</th>
      <th>Surveyor ref</th>
      <th>Expiry date</th>
      <th>Created ts</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityLedger.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.contactEmail == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.taxAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLedger.expiryDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.ledgerNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityLedger.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityLedger.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityLedger.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${liabilityLedger.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(liabilityLedger.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${liabilityLedger.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.liabilityRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLedger.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityLedger.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${liabilityLedger.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.treatyRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityLedger.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${liabilityLedger.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityLedger.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${liabilityLedger.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-ledger.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityLedger.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${liabilityLedger.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-ledger.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLedger.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-ledger.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLedger.ledgerNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLedger.ledgerNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
