<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-allocation-list: liability allocation for the monthly bordereau --%>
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
  <c:choose>
    <c:when test="${liabilityAllocation.quantity == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAllocation.expiryDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityAllocation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityAllocation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${liabilityAllocation.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityAllocation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityAllocation.quantity == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(liabilityAllocation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${liabilityAllocation.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAllocation.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-allocation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAllocation.allocationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAllocation.updatedTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAllocation.allocationNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAllocation.allocationNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.allocationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityAllocation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityAllocation.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityAllocation.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
