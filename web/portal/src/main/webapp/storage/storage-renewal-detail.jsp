<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-renewal-detail: storage renewal once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Renewal" />
</jsp:include>
<div class="qnm-page qnm-storage-renewal">
  <h1>Storage Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Storage ref</th>
      <th>Port of loading</th>
      <th>Container count</th>
      <th>Updated ts</th>
      <th>Voyage ref</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageRenewal.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageRenewal.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(storageRenewal.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${storageRenewal.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRenewal.voyageRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRenewal.storageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRenewal.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRenewal.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageRenewal.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageRenewal.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRenewal.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRenewal.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.rate-pct.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
