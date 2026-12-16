<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-coverage-list: storage coverage for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Coverage" />
</jsp:include>
<div class="qnm-page qnm-storage-coverage">
  <h1>Storage Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Storage ref</th>
      <th>Treaty ref</th>
      <th>Voyage ref</th>
      <th>Peril code</th>
      <th>Quantity</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageCoverage.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-coverage.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCoverage.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(storageCoverage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageCoverage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${storageCoverage.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-coverage.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageCoverage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${storageCoverage.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-coverage.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCoverage.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageCoverage.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageCoverage.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(storageCoverage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${storageCoverage.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-coverage.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageCoverage.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${storageCoverage.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-coverage.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCoverage.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCoverage.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-coverage.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCoverage.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-coverage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCoverage.storageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCoverage.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-coverage.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCoverage.quantity == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCoverage.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCoverage.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-coverage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCoverage.quantity == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCoverage.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-coverage.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageCoverage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${storageCoverage.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-coverage.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storageCoverage.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageCoverage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${storageCoverage.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-coverage.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCoverage.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCoverage.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-coverage.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCoverage.lienFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="coverageNo">Coverage no</label>
    <input type="text" id="coverageNo" name="coverageNo" value="${fn:escapeXml(storageCoverage.coverageNo)}" />
    <span class="hint"><fmt:message key="hint.coverage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageCoverage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="coverageNo">Coverage no</label>
    <input type="text" id="coverageNo" name="coverageNo" value="${fn:escapeXml(storageCoverage.coverageNo)}" />
    <span class="hint"><fmt:message key="hint.coverage-no" /></span>
  </div>
  <c:if test="${storageCoverage.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-coverage.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCoverage.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-coverage.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCoverage.contactEmail == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
