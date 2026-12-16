<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-condition-summary: transit condition when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Condition" />
</jsp:include>
<div class="qnm-page qnm-transit-condition">
  <h1>Transit Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Transit ref</th>
      <th>Expiry date</th>
      <th>Priority</th>
      <th>Status code</th>
      <th>Country code</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitCondition.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${transitCondition.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-condition.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCondition.createdBy == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCondition.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(transitCondition.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitCondition.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitCondition.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-condition.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCondition.transitRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCondition.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitCondition.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCondition.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitCondition.priority == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCondition.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitCondition.conditionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-condition.condition-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
