<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-fleet-allocation-list: emea fleet allocation for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Fleet Allocation" />
</jsp:include>
<div class="qnm-page qnm-emea-fleet-allocation">
  <h1>Emea Fleet Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Fleet ref</th>
      <th>Created by</th>
      <th>Cargo class</th>
      <th>Voyage ref</th>
      <th>Updated ts</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaFleetAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="allocationNo">Allocation no</label>
    <input type="text" id="allocationNo" name="allocationNo" value="${fn:escapeXml(emeaFleetAllocation.allocationNo)}" />
    <span class="hint"><fmt:message key="hint.allocation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaFleetAllocation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetAllocation.cargoClass == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetAllocation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetAllocation.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetAllocation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetAllocation.allocationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetAllocation.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetAllocation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetAllocation.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetAllocation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetAllocation.fleetRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetAllocation.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetAllocation.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-allocation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetAllocation.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-allocation.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetAllocation.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetAllocation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaFleetAllocation.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaFleetAllocation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${emeaFleetAllocation.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-allocation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetAllocation.allocationNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetAllocation.allocationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetAllocation.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-allocation.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetAllocation.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-allocation.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetAllocation.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-allocation.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetAllocation.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetAllocation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetAllocation.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-allocation.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetAllocation.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-allocation.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetAllocation.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-allocation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetAllocation.allocationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaFleetAllocation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetAllocation.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetAllocation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetAllocation.allocationNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetAllocation.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-allocation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetAllocation.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-allocation.cargo-class.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
