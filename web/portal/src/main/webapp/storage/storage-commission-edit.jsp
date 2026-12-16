<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-commission-edit: storage commission for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Commission" />
</jsp:include>
<div class="qnm-page qnm-storage-commission">
  <h1>Storage Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Storage ref</th>
      <th>Created ts</th>
      <th>Status code</th>
      <th>Quantity</th>
      <th>Vessel name</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(storageCommission.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCommission.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCommission.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-commission.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-commission.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageCommission.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCommission.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCommission.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-commission.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-commission.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${storageCommission.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-commission.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCommission.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCommission.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-commission.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCommission.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCommission.grossAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCommission.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
