<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-manifest-edit: reinsurance manifest so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Manifest" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-manifest">
  <h1>Reinsurance Manifest</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Manifest no</th>
      <th>Reinsurance ref</th>
      <th>Contact email</th>
      <th>Priority</th>
      <th>Sum insured</th>
      <th>Settlement date</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceManifestList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.manifestNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${reinsuranceManifest.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceManifest.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-manifest.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(reinsuranceManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(reinsuranceManifest.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${reinsuranceManifest.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-manifest.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceManifest.grossAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceManifest.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceManifest.vesselName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceManifest.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-manifest.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(reinsuranceManifest.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceManifest.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceManifest.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceManifest.grossAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceManifest.manifestNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceManifest.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsuranceManifest.manifestNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceManifest.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-manifest.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceManifest.settlementDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceManifest.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-manifest.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(reinsuranceManifest.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${reinsuranceManifest.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-manifest.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceManifest.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceManifest.manifestNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.manifestNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceManifest.cancelledFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceManifest.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${reinsuranceManifest.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-manifest.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceManifest.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-manifest.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceManifest.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceManifest.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-manifest.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(reinsuranceManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(reinsuranceManifest.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(reinsuranceManifest.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceManifest.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(reinsuranceManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <c:if test="${reinsuranceManifest.manifestNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceManifest.settlementDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceManifest.grossAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceManifest.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
