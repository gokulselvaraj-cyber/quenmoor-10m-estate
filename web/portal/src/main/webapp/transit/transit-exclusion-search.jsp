<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-exclusion-search: transit exclusion so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Exclusion" />
</jsp:include>
<div class="qnm-page qnm-transit-exclusion">
  <h1>Transit Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Transit ref</th>
      <th>Status code</th>
      <th>Quantity</th>
      <th>Deductible amount</th>
      <th>Created by</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitExclusion.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitExclusion.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${transitExclusion.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exclusion.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.exclusionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExclusion.transitRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitExclusion.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitExclusion.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitExclusion.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${transitExclusion.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exclusion.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExclusion.settlementDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(transitExclusion.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${transitExclusion.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exclusion.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exclusion.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitExclusion.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitExclusion.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exclusion.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitExclusion.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${transitExclusion.priority == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitExclusion.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExclusion.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitExclusion.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitExclusion.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExclusion.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exclusion.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExclusion.netAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExclusion.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exclusion.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExclusion.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitExclusion.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExclusion.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExclusion.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExclusion.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exclusion.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitExclusion.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
