<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-allocation-edit: liability allocation after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Allocation" />
</jsp:include>
<div class="qnm-page qnm-liability-allocation">
  <h1>Liability Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Liability ref</th>
      <th>Updated ts</th>
      <th>Broker ref</th>
      <th>Quantity</th>
      <th>Contact email</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityAllocation.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAllocation.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(liabilityAllocation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityAllocation.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityAllocation.lienFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAllocation.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-allocation.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAllocation.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAllocation.portOfDischarge == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-allocation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAllocation.lienFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAllocation.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-allocation.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAllocation.updatedTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAllocation.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAllocation.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.voyageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
