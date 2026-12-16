<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-limit-search: transit limit so finance can reconcile --%>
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
  <c:if test="${transitLimit.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(transitLimit.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${transitLimit.reserveAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitLimit.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${transitLimit.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-limit.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitLimit.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLimit.transitRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitLimit.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitLimit.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${transitLimit.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-limit.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitLimit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitLimit.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitLimit.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${transitLimit.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-limit.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(transitLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <c:if test="${transitLimit.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-limit.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLimit.voyageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitLimit.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.quantity}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
