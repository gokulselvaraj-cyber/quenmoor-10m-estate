<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-referral-edit: cargo referral ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Referral" />
</jsp:include>
<div class="qnm-page qnm-cargo-referral">
  <h1>Cargo Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Cargo ref</th>
      <th>Priority</th>
      <th>Remarks</th>
      <th>Updated ts</th>
      <th>Insured name</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoReferral.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReferral.approvedFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoReferral.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReferral.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-referral.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoReferral.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReferral.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoReferral.ratePct == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReferral.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-referral.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(cargoReferral.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${cargoReferral.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-referral.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(cargoReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoReferral.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${cargoReferral.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-referral.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(cargoReferral.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${cargoReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReferral.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-referral.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoReferral.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(cargoReferral.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReferral.lienFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReferral.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoReferral.referralNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(cargoReferral.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${cargoReferral.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-referral.priority.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReferral.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-referral.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReferral.updatedTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoReferral.updatedTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReferral.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-referral.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(cargoReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReferral.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(cargoReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${cargoReferral.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-referral.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(cargoReferral.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReferral.insuredName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoReferral.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
