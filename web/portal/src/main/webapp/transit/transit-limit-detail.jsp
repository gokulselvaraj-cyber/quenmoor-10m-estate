<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-limit-detail: transit limit when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Limit" />
</jsp:include>
<div class="qnm-page qnm-transit-limit">
  <h1>Transit Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Transit ref</th>
      <th>Settlement date</th>
      <th>Sum insured</th>
      <th>Treaty ref</th>
      <th>Quantity</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitLimit.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitLimit.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitLimit.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-limit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitLimit.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitLimit.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-limit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLimit.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitLimit.transitRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitLimit.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitLimit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${transitLimit.surveyorRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitLimit.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-limit.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitLimit.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLimit.treatyRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitLimit.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitLimit.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-limit.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(transitLimit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${transitLimit.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitLimit.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLimit.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitLimit.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${transitLimit.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-limit.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitLimit.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-limit.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitLimit.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLimit.quantity == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitLimit.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-limit.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLimit.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
