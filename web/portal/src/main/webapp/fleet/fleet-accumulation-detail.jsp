<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-accumulation-detail: fleet accumulation before it reaches the ledger --%>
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
  <c:if test="${fleetAccumulation.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.lineCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.updatedTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetAccumulation.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${fleetAccumulation.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetAccumulation.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${fleetAccumulation.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetAccumulation.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(fleetAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${fleetAccumulation.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetAccumulation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${fleetAccumulation.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.voyageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetAccumulation.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(fleetAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(fleetAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${fleetAccumulation.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetAccumulation.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetAccumulation.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(fleetAccumulation.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${fleetAccumulation.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.grossWeightKg == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(fleetAccumulation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
