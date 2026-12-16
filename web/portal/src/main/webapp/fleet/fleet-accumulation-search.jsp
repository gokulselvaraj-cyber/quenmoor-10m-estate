<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-accumulation-search: fleet accumulation before it reaches the ledger --%>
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
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetAccumulation.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetAccumulation.lineCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetAccumulation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${fleetAccumulation.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-accumulation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAccumulation.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-accumulation.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetAccumulation.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetAccumulation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetAccumulation.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetAccumulation.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetAccumulation.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.voyageRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetAccumulation.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetAccumulation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${fleetAccumulation.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAccumulation.accumulationNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAccumulation.perilCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetAccumulation.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAccumulation.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
