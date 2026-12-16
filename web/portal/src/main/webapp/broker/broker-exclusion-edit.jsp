<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-exclusion-edit: broker exclusion when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Exclusion" />
</jsp:include>
<div class="qnm-page qnm-broker-exclusion">
  <h1>Broker Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Broker ref</th>
      <th>Contact email</th>
      <th>Currency code</th>
      <th>Updated ts</th>
      <th>Peril code</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerExclusion.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${brokerExclusion.exclusionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exclusion.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExclusion.brokerRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExclusion.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExclusion.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(brokerExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${brokerExclusion.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exclusion.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExclusion.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExclusion.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExclusion.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exclusion.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExclusion.exclusionNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExclusion.exclusionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerExclusion.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerExclusion.brokerRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExclusion.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExclusion.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerExclusion.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerExclusion.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${brokerExclusion.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exclusion.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exclusion.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExclusion.exclusionNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExclusion.exclusionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExclusion.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exclusion.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExclusion.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExclusion.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerExclusion.portOfLoading == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExclusion.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExclusion.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.gross-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
