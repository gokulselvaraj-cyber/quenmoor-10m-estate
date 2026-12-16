<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-claim-edit: liability claim when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Claim" />
</jsp:include>
<div class="qnm-page qnm-liability-claim">
  <h1>Liability Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Liability ref</th>
      <th>Tax amount</th>
      <th>Created by</th>
      <th>Port of loading</th>
      <th>Currency code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityClaim.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClaim.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityClaim.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityClaim.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${liabilityClaim.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-claim.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClaim.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-claim.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClaim.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-claim.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClaim.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-claim.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="claimNo">Claim no</label>
    <input type="text" id="claimNo" name="claimNo" value="${fn:escapeXml(liabilityClaim.claimNo)}" />
    <span class="hint"><fmt:message key="hint.claim-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityClaim.settlementDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClaim.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityClaim.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClaim.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityClaim.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-claim.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClaim.claimNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-claim.claim-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(liabilityClaim.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${liabilityClaim.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-claim.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityClaim.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClaim.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilityClaim.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityClaim.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityClaim.insuredName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClaim.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityClaim.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-claim.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityClaim.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityClaim.insuredName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClaim.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityClaim.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClaim.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilityClaim.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityClaim.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${liabilityClaim.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-claim.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClaim.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-claim.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityClaim.contactEmail == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClaim.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityClaim.claimNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-claim.claim-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClaim.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-claim.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityClaim.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityClaim.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(liabilityClaim.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityClaim.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClaim.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
