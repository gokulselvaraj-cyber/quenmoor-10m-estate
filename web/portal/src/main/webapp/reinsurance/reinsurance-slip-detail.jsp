<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-slip-detail: reinsurance slip before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Slip" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-slip">
  <h1>Reinsurance Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Reinsurance ref</th>
      <th>Gross amount</th>
      <th>Peril code</th>
      <th>Cargo class</th>
      <th>Contact email</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceSlip.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceSlip.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSlip.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-slip.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(reinsuranceSlip.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${reinsuranceSlip.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceSlip.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceSlip.slipNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceSlip.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${reinsuranceSlip.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-slip.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceSlip.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(reinsuranceSlip.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${reinsuranceSlip.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(reinsuranceSlip.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceSlip.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsuranceSlip.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-slip.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceSlip.reinsuranceRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(reinsuranceSlip.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${reinsuranceSlip.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-slip.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-slip.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceSlip.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceSlip.slipNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceSlip.grossAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(reinsuranceSlip.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${reinsuranceSlip.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-slip.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
