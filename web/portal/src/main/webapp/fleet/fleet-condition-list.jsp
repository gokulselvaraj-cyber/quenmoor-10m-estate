<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-condition-list: fleet condition for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Condition" />
</jsp:include>
<div class="qnm-page qnm-fleet-condition">
  <h1>Fleet Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Fleet ref</th>
      <th>Effective date</th>
      <th>Quantity</th>
      <th>Reserve amount</th>
      <th>Voyage ref</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(fleetCondition.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${fleetCondition.conditionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCondition.voyageRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCondition.remarks == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetCondition.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetCondition.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${fleetCondition.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-condition.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetCondition.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(fleetCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
