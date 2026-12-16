<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-commission-edit: liability commission for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Commission" />
</jsp:include>
<div class="qnm-page qnm-liability-commission">
  <h1>Liability Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Liability ref</th>
      <th>Reserve amount</th>
      <th>Contact email</th>
      <th>Surveyor ref</th>
      <th>Insured name</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityCommission.createdBy == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCommission.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-commission.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(liabilityCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCommission.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCommission.effectiveDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCommission.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityCommission.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCommission.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCommission.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-commission.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-commission.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-commission.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(liabilityCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilityCommission.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCommission.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCommission.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCommission.createdBy == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCommission.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-commission.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(liabilityCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilityCommission.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCommission.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
