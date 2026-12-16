<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-accumulation-list: fleet accumulation for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Accumulation" />
</jsp:include>
<div class="qnm-page qnm-fleet-accumulation">
  <h1>Fleet Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Fleet ref</th>
      <th>Line count</th>
      <th>Voyage ref</th>
      <th>Created ts</th>
      <th>Quantity</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetAccumulation.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(fleetAccumulation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetAccumulation.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetAccumulation.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(fleetAccumulation.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${fleetAccumulation.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetAccumulation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetAccumulation.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetAccumulation.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.accumulationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetAccumulation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(fleetAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetAccumulation.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetAccumulation.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetAccumulation.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.accumulationNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.accumulationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetAccumulation.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(fleetAccumulation.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetAccumulation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(fleetAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetAccumulation.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${fleetAccumulation.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.surveyorRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetAccumulation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${fleetAccumulation.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.voyage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
