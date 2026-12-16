<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-audit-detail: liability audit when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Audit" />
</jsp:include>
<div class="qnm-page qnm-liability-audit">
  <h1>Liability Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Liability ref</th>
      <th>Cargo class</th>
      <th>Treaty ref</th>
      <th>Expiry date</th>
      <th>Country code</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityAudit.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${liabilityAudit.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-audit.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAudit.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAudit.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilityAudit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${liabilityAudit.auditNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAudit.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-audit.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAudit.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAudit.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAudit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAudit.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-audit.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAudit.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAudit.treatyRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAudit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAudit.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-audit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAudit.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAudit.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-audit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAudit.auditNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAudit.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-audit.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAudit.liabilityRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAudit.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAudit.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAudit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAudit.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAudit.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAudit.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAudit.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-audit.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityAudit.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityAudit.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAudit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAudit.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-audit.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityAudit.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityAudit.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAudit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityAudit.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityAudit.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityAudit.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-audit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAudit.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-audit.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAudit.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-audit.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAudit.expiryDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAudit.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAudit.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-audit.treaty-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
