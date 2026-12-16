<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-peril-summary: reinsurance peril for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Peril" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-peril">
  <h1>Reinsurance Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Reinsurance ref</th>
      <th>Voyage ref</th>
      <th>Expiry date</th>
      <th>Vessel name</th>
      <th>Approved flag</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsurancePerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsurancePeril.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-peril.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePeril.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-peril.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePeril.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-peril.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePeril.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePeril.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePeril.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-peril.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePeril.perilNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePeril.perilNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePeril.perilNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-peril.peril-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePeril.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-peril.priority.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePeril.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-peril.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsurancePeril.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePeril.vesselName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePeril.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(reinsurancePeril.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePeril.expiryDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePeril.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePeril.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-peril.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(reinsurancePeril.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilNo">Peril no</label>
    <input type="text" id="perilNo" name="perilNo" value="${fn:escapeXml(reinsurancePeril.perilNo)}" />
    <span class="hint"><fmt:message key="hint.peril-no" /></span>
  </div>
  <c:if test="${reinsurancePeril.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-peril.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePeril.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-peril.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsurancePeril.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsurancePeril.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-peril.reinsurance-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(reinsurancePeril.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${reinsurancePeril.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-peril.priority.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePeril.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-peril.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePeril.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-peril.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
