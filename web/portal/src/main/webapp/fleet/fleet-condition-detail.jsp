<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-condition-detail: fleet condition for the monthly bordereau --%>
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
  <c:choose>
    <c:when test="${fleetCondition.voyageRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCondition.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-condition.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCondition.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-condition.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCondition.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-condition.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetCondition.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCondition.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCondition.reserveAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetCondition.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCondition.grossWeightKg == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCondition.fleetRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCondition.conditionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCondition.reserveAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetCondition.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${fleetCondition.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-condition.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCondition.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-condition.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(fleetCondition.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCondition.reserveAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCondition.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-condition.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCondition.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-condition.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCondition.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCondition.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCondition.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-condition.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(fleetCondition.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${fleetCondition.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-condition.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCondition.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-condition.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetCondition.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
