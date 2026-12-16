<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-limit-list: offshore limit once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Limit" />
</jsp:include>
<div class="qnm-page qnm-offshore-limit">
  <h1>Offshore Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Offshore ref</th>
      <th>Effective date</th>
      <th>Country code</th>
      <th>Approved flag</th>
      <th>Reserve amount</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(offshoreLimit.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(offshoreLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <c:if test="${offshoreLimit.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-limit.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLimit.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-limit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLimit.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-limit.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLimit.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-limit.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(offshoreLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <c:if test="${offshoreLimit.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-limit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreLimit.offshoreRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLimit.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreLimit.approvedFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLimit.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreLimit.limitNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreLimit.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLimit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreLimit.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-limit.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreLimit.approvedFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLimit.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(offshoreLimit.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreLimit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreLimit.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreLimit.contactEmail == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLimit.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreLimit.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-limit.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
