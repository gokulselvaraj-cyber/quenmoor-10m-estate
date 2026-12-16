<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-allocation-detail: liability allocation for the monthly bordereau --%>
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
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(liabilityAllocation.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${liabilityAllocation.allocationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAllocation.quantity == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAllocation.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAllocation.quantity == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-allocation.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityAllocation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityAllocation.allocationNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.allocationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAllocation.expiryDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityAllocation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${liabilityAllocation.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-allocation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAllocation.voyageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-allocation.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(liabilityAllocation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityAllocation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${liabilityAllocation.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAllocation.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAllocation.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-allocation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAllocation.allocationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAllocation.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAllocation.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAllocation.allocationNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(liabilityAllocation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${liabilityAllocation.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-allocation.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityAllocation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityAllocation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${liabilityAllocation.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAllocation.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-allocation.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAllocation.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-allocation.quantity.notice" />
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
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
