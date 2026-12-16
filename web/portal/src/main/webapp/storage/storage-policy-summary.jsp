<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-policy-summary: storage policy when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Policy" />
</jsp:include>
<div class="qnm-page qnm-storage-policy">
  <h1>Storage Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Storage ref</th>
      <th>Settlement date</th>
      <th>Vessel name</th>
      <th>Status code</th>
      <th>Approved flag</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storagePolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(storagePolicy.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storagePolicy.statusCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePolicy.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePolicy.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePolicy.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePolicy.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-policy.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storagePolicy.policyNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-policy.policy-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storagePolicy.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${storagePolicy.vesselName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePolicy.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePolicy.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-policy.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storagePolicy.policyNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePolicy.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePolicy.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePolicy.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-policy.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${storagePolicy.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-policy.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storagePolicy.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-policy.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storagePolicy.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storagePolicy.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-policy.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storagePolicy.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-policy.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${storagePolicy.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-policy.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePolicy.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePolicy.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePolicy.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePolicy.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePolicy.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-policy.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePolicy.statusCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePolicy.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePolicy.approvedFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePolicy.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePolicy.storageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePolicy.storageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
